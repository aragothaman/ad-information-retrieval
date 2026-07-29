// Copyright 2015, University of Freiburg,
// Chair of Algorithms and Data Structures.
// Author: Björn Buchhold <buchhold>.

#ifndef INVERTED_INDEX_H
#define INVERTED_INDEX_H

#include <unordered_map>
#include <string>
#include <vector>

using std::string;
using std::vector;

// A simple inverted index, as explained in the lecture.
class InvertedIndex {
  public:
  // Default construction / copy / move is alright.
  // No manual code needed for now.

  // Constructs inverted index from given file.
  // The format is one record per line.
  void readFromFile(const string& fileName);

  std::unordered_map<string, vector<int>> _invertedLists;

  // The the lowercase version of a string.
  inline static string getLowercase(const string& orig);
};

// Inline methods
// ____________________________________________________________________________
string InvertedIndex::getLowercase(const string& orig) {
  string retVal;
  retVal.reserve(orig.size());
  for (size_t i = 0; i < orig.size(); ++i) {
    retVal += tolower(orig[i]);
  }
  return retVal;
}
#endif  // INVERTED_INDEX_H
