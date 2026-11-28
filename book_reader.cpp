#include "book_reader.h"

#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include <cstdlib>
#include <limits>

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

#define pagelength 25


static void clearScreen() {
#ifdef _WIN32
    std::system("cls");
#else
    std::system("clear");
#endif
}



void printpage(std::ifstream& file, int& current_page, const std::vector<std::streampos>& page_offsets) {
    std::string line;
    file.clear();
    file.seekg(page_offsets[current_page]);
    for (int i = 0; i < pagelength && std::getline(file, line); i++) {
        std::cout << line << '\n';
    }
    std::cout <<"page## "<<current_page << " ##\n";
}

int readbook(std::string bookpath) {
    std::vector<std::streampos> page_offsets;
    std::ifstream book(bookpath);
    if (!book.is_open()) {
        std::cerr << "Could not open file.\n";
        return 1;
    }

    page_offsets.push_back(book.tellg());
    int current_page = 0;
    int command = 0;

    while (true) {
        clearScreen();
        printpage(book, current_page, page_offsets);

        std::streampos next_offset = book.tellg();
        std::cout << "1)next \n2)prev  \nanthing else to quit :";
        std::cin >> command;
        if (!std::cin) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return 0;
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        if (command == 1) {
            std::string probe;
            book.clear();
            book.seekg(next_offset);
            if (next_offset != std::streampos(-1) && std::getline(book, probe)) {
                current_page++;
                if (current_page == static_cast<int>(page_offsets.size())) {
                    page_offsets.push_back(next_offset);
                }
            }
        } else if (command == 2 && current_page > 0) {
            current_page--;
        } else {
            return 0;
        }
    }
}

