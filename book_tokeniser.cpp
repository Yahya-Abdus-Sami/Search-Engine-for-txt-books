#include "book_tokeniser.h"

#include <iostream>
#include <sstream>

bookRepresentation::bookRepresentation(std::string filename, int id) : docid(id) {
    Bookfile.open(filename);
    if (!Bookfile.is_open()) {
        std::cerr << "Could not open file: " << filename << std::endl;
    }
}

void bookRepresentation::excludeboilerplate() {
    bool found_marker = false;
    std::string line;
    for (int i = 0; i < 50 && std::getline(Bookfile, line); ++i) {
        if (line.rfind("***", 0) == 0) {
            found_marker = true;
            break;
        }
    }
    if (!found_marker) {
        Bookfile.clear();
        Bookfile.seekg(0, std::ios::beg);
    }
}

std::string bookRepresentation::readCurrLine() {
    std::string line;
    if (!std::getline(Bookfile, line) || line.rfind("***", 0) == 0) return "";

    for (int i = 0; i < (int)line.length(); i++) {
        if (line[i] >= 'A' && line[i] <= 'Z') {
            line[i] += ('a' - 'A');
        } else if ((line[i] >= 'a' && line[i] <= 'z') || line[i] == '-') {
        } else {
            line[i] = ' ';
        }
    }

    return line;
}

void bookRepresentation::tokenize(std::string line) {
    std::string b;
    std::stringstream a(line);

    while (a >> b) {
        bookwords.push_back(b);
    }
}

void bookRepresentation::tokenizeWhole() {
    this->excludeboilerplate();
    std::string line;
    while (std::getline(Bookfile, line)) {
        if (line.rfind("***", 0) == 0) break;
        for (int i = 0; i < (int)line.length(); i++) {
            if (line[i] >= 'A' && line[i] <= 'Z') {
                line[i] += ('a' - 'A');
            } else if ((line[i] >= 'a' && line[i] <= 'z') || line[i] == '-') {
            } else {
                line[i] = ' ';
            }
        }
        this->tokenize(line);
    }
}