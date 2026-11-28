#ifndef BOOK_TOKENISER_H
#define BOOK_TOKENISER_H

#include <string>
#include <vector>
#include <fstream>

class bookRepresentation {
public:
    int docid;
    std::vector<std::string> bookwords;
    std::ifstream Bookfile;
    bookRepresentation(std::string filename, int id);
    void excludeboilerplate();
    std::string readCurrLine();
    void tokenize(std::string line);
    void tokenizeWhole();
};

#endif