#ifndef INVERTED_INDEX_H
#define INVERTED_INDEX_H

#include <string>
#include <unordered_map>
#include "LinkedList.h"

struct posting {
    int documentID;
    int frequency;
    posting(int id, int freq = 1);
};

class invertedIndex {
private:
    std::unordered_map<std::string, list<posting>> indexData;
    
public:
    void addOccurance(std::string word, int bookid);
    list<posting>* getlist(const std::string& word);
    int getFrequency(std::string word, int bookid);
};

#endif