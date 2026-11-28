#include "Inverted_index.h"

posting::posting(int id, int freq) {
    documentID = id;
    frequency = freq;
}

void invertedIndex::addOccurance(std::string word, int bookid) {
    list<posting>& testposting = indexData.try_emplace(word).first->second;

    node<posting>* curr = testposting.head;
    node<posting>* prev = nullptr;

    while (curr != nullptr) {
        if (curr->data.documentID == bookid) {
            curr->data.frequency++;
            return;
        }
        if (curr->data.documentID > bookid) {
            break;
        }
        prev = curr;
        curr = curr->next;
    }

    node<posting>* newNode = new node<posting>(posting(bookid), curr);

    if (prev == nullptr) {
        testposting.head = newNode;
    } else {
        prev->next = newNode;
    }

    if (curr == nullptr) {
        testposting.tail = newNode;
    }

    testposting.count++;
}

list<posting>* invertedIndex::getlist(const std::string& word) {
    auto it = indexData.find(word);

    if (it == indexData.end()) {
        return nullptr;
    }
    return &it->second;
}

int invertedIndex::getFrequency(std::string word, int bookid) {
    auto it = indexData.find(word);

    if (it == indexData.end()) {
        return 0;
    }
    const list<posting>& a = it->second;
    node<posting>* curr = a.head;
    while (curr != nullptr) {
        if (curr->data.documentID == bookid) {
            return curr->data.frequency;
        }
        curr = curr->next;
    }
    return 0;
}