// Copyright 2015, University of Freiburg,
// Chair of Algorithms and Data Structures.
// Author: Björn Buchhold <buchhold>.

#include <iostream>
#include <string>
#include "./InvertedIndex.h"

int main(int argc, char** argv) {
  if (argc != 2) {
    std::cerr << "Usage ./InvertedIndexMain <file>\n";
    exit(1);
  }
  string fileName = argv[1];
  InvertedIndex ii;
  ii.readFromFile(fileName);

  for (auto it = ii._invertedLists.begin();
      it != ii._invertedLists.end();
      ++it) {
    std::cout << it->first << ' ' << it->second.size() << std::endl;
  }
}

