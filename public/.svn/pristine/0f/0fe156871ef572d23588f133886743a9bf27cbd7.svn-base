// Copyright 2015, University of Freiburg,
// Chair of Algorithms and Data Structures.
// Author: Björn Buchhold <buchhold>.

#include <unordered_set>
#include <iostream>
#include <fstream>
#include <algorithm>
#include <string>
#include "./InvertedIndex.h"

// _____________________________________________________________________________
void InvertedIndex::readFromFile(const string& fileName) {
  string line;
  std::ifstream in(fileName.c_str());
  int docId = 0;
  while (std::getline(in, line)) {
    docId++;
    if (docId % 10000 == 1) std::cout << "doc: " << docId << std::endl;
    size_t i = 0;
    size_t start = 0;
    while (i <= line.size()) {
      // The  > 0 so that we don't split at non-ascii chars.
      // It is very important that one can search for "björn" :-).
      if (i == line.size() || (line[i] > 0 && !isalnum(line[i])))  {
        if (i > start) {
          string word = getLowercase(line.substr(start, i - start));
          // Automatically default constructs a list if the
          // word is seen for the first time.
          _invertedLists[word].push_back(docId);
        }
        start = i + 1;
      }
      ++i;
    }
  }
}
