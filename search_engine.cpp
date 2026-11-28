#include <iostream>
#include <sstream>
#include <fstream>
#include <unordered_map>
#include <vector>
#include <cstdlib>
#include "book_tokeniser.h"
#include "inverted_index.h"
#include "book_reader.h"

int partician(std::vector<posting>& a, int start, int end) {
    int key = a[end].frequency;
    int border = start - 1;

    for (int trav = start; trav < end; trav++) {
        if (a[trav].frequency > key) {
            border++;
            posting temp = a[border];
            a[border] = a[trav];
            a[trav] = temp;
        }
    }

    posting temp = a[end];
    a[end] = a[border + 1];
    a[border + 1] = temp;

    return border + 1;
}

void quicksort(std::vector<posting>& a, int start, int end) {
    if (start >= end) return;
    int pivot = partician(a, start, end);
    quicksort(a, start, pivot - 1);
    quicksort(a, pivot + 1, end);
}

void sortvec(std::vector<posting>& a) {
    if (a.empty()) return;
    quicksort(a, 0, (int)a.size() - 1);
}




std::vector<posting> toVector(const list<posting>* lst) {
    std::vector<posting> out;
    if(!lst) return out;
    for(node<posting>* a=lst->head; a ;a=a->next ){
        out.push_back(a->data);
    }
    return out;
}

std::vector<std::string> tokenizesearch(std::string searchquerie){
    std::vector<std::string> out;
    for (int i = 0; i < (int)searchquerie.length(); i++) {
            if (searchquerie[i] >= 'A' &&searchquerie[i] <= 'Z') {
                searchquerie[i] += ('a' - 'A');
            } else if ((searchquerie[i] >= 'a' &&searchquerie[i] <= 'z') || searchquerie[i] == '-') {
            } else {
                searchquerie[i] = ' ';
            }
        
    }
    std::string b;
    std::stringstream a(searchquerie);

    while (a >> b) {
        out.push_back(b);
    }
    return out;
}

class SearchEngine{
    private:
    invertedIndex index;
    

    public:
        std::unordered_map<int,std::string> booknameLookupTable;
        void buildIndex(bookRepresentation& book){
            for (const std::string& word : book.bookwords) {
            index.addOccurance(word, book.docid);
            }
        }
        invertedIndex& getIndex(){
            return index;
        }
        list<posting>* searchWord(std::string word) {
            return index.getlist(word);   
        }
};


SearchEngine engine;


int init_engine(){
    std::ifstream file("books_manifest.csv");
    if (!file.is_open()) {
        std::cerr << "Could not open books_manifest.csv\n";
        return 1;
    }
    std::string line;
    std::getline(file, line); // skip header

    while (std::getline(file, line)) {

        if (line.empty()) continue;
        size_t commaPos = line.find(',');
        if (commaPos != std::string::npos) {
            int id = std::stoi(line.substr(0, commaPos));
            std::string name = line.substr(commaPos + 1);

            if (!name.empty() && name.back() == '\r') {
                name.pop_back();
            }
            engine.booknameLookupTable[id]=name;
            std::string bookpath;
            bookpath += "books/";
            bookpath += std::to_string(id);
            bookpath += ".txt";

            bookRepresentation currentBook(bookpath,id);
            currentBook.tokenizeWhole();
            engine.buildIndex(currentBook);
        }
        

    }
    return 0;



}

void printResults(const std::vector<posting>& results) {

    if (results.empty()) {
        std::cout << "No matching books found.\n";
        return;
    }

    std::cout << "\nFound " << results.size() << " matching books:\n\n";

    for (const posting& p : results) {
        auto it = engine.booknameLookupTable.find(p.documentID);
        std::string name = (it != engine.booknameLookupTable.end())
            ? it->second
            : "Unknown";

        std::cout << "book# " << p.documentID
                  << " | Name: " << name
                  << " | Score: " << p.frequency << '\n';
    }
}
std::vector<posting> intersect(const list<posting>* a, const list<posting>* b) {
    std::vector<posting> out;
    node<posting>* i = a->head;
    node<posting>* j = b->head;

    while(i && j){
        if (i->data.documentID == j->data.documentID){
             out.push_back(posting(i->data.documentID,i->data.frequency + j->data.frequency));
            i = i->next;
            j = j->next;
        } 
        else if (i->data.documentID < j->data.documentID) {
            i = i->next;
        } else 
        {
            j = j->next;
        }
    }
    return out;
}

std::vector<posting> intersect(const std::vector<posting>& a, const list<posting>* b){
    std::vector<posting> out;
    if(!b) return out;
    size_t i = 0;
    node<posting>* j = b->head;

    while (i < a.size() && j) {
        if (a[i].documentID == j->data.documentID){
             out.push_back(posting(a[i].documentID,a[i].frequency + j->data.frequency));
            i++;
            j = j->next;
        } 
        else if (a[i].documentID < j->data.documentID) {
            i++ ;
        } 
        else {
            j = j->next;
        }
    }
    return out;
    
}

std::vector<posting> unionLists(const list<posting>* a, const list<posting>* b) {
    std::vector<posting> out;
        
    if (a == nullptr && b == nullptr) return out;
    if (a == nullptr) {
        node<posting>* i = b->head;
        while(i){
            out.push_back(posting(
                i->data.documentID,
                i->data.frequency));
            i=i->next;
        }return out;
    }
    if (b == nullptr) {
        node<posting>* i = a->head;
        while(i){
            out.push_back(posting(
                i->data.documentID,
                i->data.frequency));
            i=i->next;
        }return out;
    }

    node<posting>* i = a->head;
    node<posting>* j = b->head;

    while (i && j) {
        if (i->data.documentID == j->data.documentID) {
            out.push_back(posting(
                i->data.documentID,
                i->data.frequency + j->data.frequency
            ));
            i = i->next;
            j = j->next;
        }
        else if (i->data.documentID < j->data.documentID) {
            out.push_back(i->data);
            i = i->next;
        }
        else {
            out.push_back(j->data);
            j = j->next;
        }
    }

    while (i) {
        out.push_back(i->data);
        i = i->next;
    }

    while (j) {
        out.push_back(j->data);
        j = j->next;
    }

    return out;
}

std::vector<posting> unionLists(const std::vector<posting>& a, const list<posting>* b){
    std::vector<posting> out;
        
    if (a.size() ==0 && b == nullptr) return out;
    if (a.size() ==0) {
        node<posting>* i = b->head;
        while(i){
            out.push_back(posting(
                i->data.documentID,
                i->data.frequency));
            i=i->next;
        }return out;
    }
    if (b == nullptr) {
        return a;
    }

    int i = 0;
    node<posting>* j = b->head;

    while (i < (int)a.size()  && j) {
        if (a[i].documentID == j->data.documentID) {
            out.push_back(posting(
                a[i].documentID,
                a[i].frequency + j->data.frequency
            ));
            i++ ;
            j = j->next;
        }
        else if (a[i].documentID < j->data.documentID) {
            out.push_back(a[i]);
            i++ ;
        }
        else {
            out.push_back(j->data);
            j = j->next;
        }
    }

    while (i < (int)a.size() ) {
        out.push_back(a[i]);
        i++ ;
    }

    while (j) {
        out.push_back(j->data);
        j = j->next;
    }

    return out;
}



std::vector<posting> searchAND(const std::vector<std::string>& terms) {
    std::vector<posting> res;
    if(terms.empty())return res;
    res=toVector(engine.searchWord(terms[0]));
    for (size_t i = 1; i < terms.size(); i++) {
        list<posting>* a = engine.searchWord(terms[i]);
        res=intersect(res,a);
    }
    return res;
}

std::vector<posting> searchOR(const std::vector<std::string>& terms) {
    std::vector<posting> res;
    if(terms.empty())return res;
    
    for(std::string term : terms){
        list<posting>* a = engine.searchWord(term);
        res=unionLists(res,a);
    }
    return res;
}

std::vector<posting> negate(std::vector<posting> original,std::vector<posting> neg){
    std::vector<posting> result;
    for(size_t i=0;i<original.size();i++){
        bool found=false;
        for(size_t j=0;j<neg.size();j++){
            if(original[i].documentID==neg[j].documentID){
                found=true;
            }
        }
        if (!found){
            result.push_back(original[i]);
        }
    }
    return result;

}

void printAllBooks(){
    for(const std::pair<int,std::string>& bookpair:engine.booknameLookupTable){
        std::cout<<bookpair.first<<"  |  "<<bookpair.second<<std::endl;
    }
}

void clearSearchHistory(){
    std::ofstream file("history.txt", std::ios::trunc);
    file.close();
}

void appendToHistory(std::string querie){
    std::ofstream file("history.txt", std::ios::app);
    file<<querie<<'\n';
}

void printHistory() {
    std::ifstream file("history.txt");
    if (!file.is_open()) {
        std::cout << "No search history found.\n";
        return;
    }

    std::string line;
    std::vector<std::string> result;
    while (std::getline(file, line)) {
        result.push_back(line);
    }

    if (result.empty()) {
        std::cout << "Search history is empty.\n";
        return;
    }

    for (int i = (int)result.size() - 1; i >= 0; i--) {
        std::cout << result[i] << std::endl;
    }
}

void clearScreen() {
#ifdef _WIN32
    std::system("cls");
#else
    std::system("clear");
#endif
}

void pauseForEnter() {
    std::cout << "\nPress Enter to continue...";
    std::string dummy;
    std::getline(std::cin, dummy);
}




int main() {
    if (init_engine() != 0) return 1;

    while (true) {
        clearScreen();
        std::cout<<"CUSTOM SEARCH ENGINE FOR PROJECT GLUTENBERG\n";
        std::cout<<"Yahya Abdus Sami\n";
        
        std::cout << "1) AND search\n2) OR search\n3) Negative search\n4) View history\n5) Clear history\n6) Browse books\n7) Read book\n8) Exit\nChoice: ";
        std::string choice;
        if (!std::getline(std::cin, choice)) break;
        if (choice == "8" || choice == "q" || choice == "Q") break;

        if (choice == "4") {
            clearScreen();
            printHistory();
            pauseForEnter();
            continue;
        }
        if (choice == "5") {
            clearSearchHistory();
            std::cout << "Search history cleared.\n";
            pauseForEnter();
            continue;
        }
        if (choice == "6") {
            clearScreen();
            printAllBooks();
            pauseForEnter();
            continue;
        }

        if (choice == "7") {
            std::cout << "Enter book ID: ";
            std::string idStr;
            if (!std::getline(std::cin, idStr)) break;
            try {
                int id = std::stoi(idStr);
                std::string bookpath = "books/" + std::to_string(id) + ".txt";
                readbook(bookpath);
            } catch (...) {
                std::cout << "Invalid book ID.\n";
                pauseForEnter();
            }
            continue;
        }

        if (choice == "3") {
            std::cout << "Positive query: ";
            std::string posQuery;
            if (!std::getline(std::cin, posQuery)) break;

            std::cout << "Negative query: ";
            std::string negQuery;
            if (!std::getline(std::cin, negQuery)) break;

            std::vector<std::string> posTerms = tokenizesearch(posQuery);
            std::vector<std::string> negTerms = tokenizesearch(negQuery);
            if (posTerms.empty()) {
                std::cout << "No valid positive search terms.\n";
                pauseForEnter();
                continue;
            }

            std::vector<posting> results = searchAND(posTerms);
            std::vector<posting> negPostings = searchAND(negTerms);
            results = negate(results, negPostings);

            appendToHistory("NEG | " + posQuery + " | - " + negQuery);
            sortvec(results);

            clearScreen();
            printResults(results);
            pauseForEnter();
            continue;
        }

        if (choice != "1" && choice != "2") {
            std::cout << "Invalid choice.\n";
            pauseForEnter();
            continue;
        }

        std::cout << "Query: ";
        std::string query;
        if (!std::getline(std::cin, query)) break;

        std::vector<std::string> terms = tokenizesearch(query);
        if (terms.empty()) {
            std::cout << "No valid search terms.\n";
            pauseForEnter();
            continue;
        }

        std::string mode = (choice == "1") ? "AND" : "OR";
        appendToHistory(mode + " | " + query);

        std::vector<posting> results;
        if (choice == "1") {
            results = searchAND(terms);
        } else {
            results = searchOR(terms);
        }
        sortvec(results);

        clearScreen();
        printResults(results);
        pauseForEnter();
    }

    return 0;
}
