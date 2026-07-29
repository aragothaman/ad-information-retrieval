// Copyright 2015, University of Freiburg,
// Chair of Algorithms and Data Structures.
// Author: Björn Buchhold <buchhold>.

#include <assert.h>
#include <unordered_set>
#include <iostream>
#include <fstream>
#include <algorithm>
#include <string>
#include <vector>
#include <limits>
#include "./ListIntersection.h"

// _____________________________________________________________________________
ListIntersection::PostingList ListIntersection::readPostingListAscii(
    const string& fileName, size_t N, size_t times) const {
  // Make sure that no overflow occurs.
  assert(times * N < size_t(std::numeric_limits<DocId>::max()));

  std::ifstream f(fileName.c_str());
  PostingList list;
  vector<DocId> docIds;
  vector<Score> scores;
  int nextDocId;
  int nextScore;
  while (f >> nextDocId >> nextScore) {
    docIds.emplace_back(nextDocId);
    scores.emplace_back(nextScore);
  }
  size_t n = docIds.size();
  list.reserve(n);
  for (size_t i = 0; i < times; ++i) {
    for (size_t j = 0; j < n; ++j) {
      list.emplace_back(Posting { static_cast<DocId>(docIds[j] + (i * N)),
          scores[j] });
    }
  }
  return list;
}

// _____________________________________________________________________________
ListIntersection::PostingList ListIntersection::intersectBaseline(
    const PostingList& a,
    const PostingList& b) const {
  // Straightforward implementation of intersect method.
  // Nothing super-slow but not improved for performance.
  PostingList result;
  result.reserve(std::min(a.size(), b.size()));

  PostingList& l1 = const_cast<PostingList&>(a);
  PostingList& l2 = const_cast<PostingList&>(b);
  DocId sent = std::numeric_limits<DocId>::max();
  l1.push_back(Posting { sent, 1 });
  l2.push_back(Posting { sent, 1 });

  size_t i = 0;
  size_t j = 0;
  while (true) {
    while (a[i]._docId < b[j]._docId) { ++i; }
    while (a[i]._docId > b[j]._docId) { ++j; }
    if (a[i]._docId == b[j]._docId) {
      result.emplace_back(Posting { a[i]._docId, a[i]._score + b[j]._score });
      ++i;
      ++j;
    }
    if (a[i - 1]._docId == sent) { break; }
  }
  l1.pop_back();
  l2.pop_back();
  result.pop_back();
  return result;
}

// _____________________________________________________________________________
int ListIntersection::checksum(const PostingList& list) const {
  int sum = 0;
  for (auto posting : list) {
    // This line can, and will produce integer overflows (for large lists).
    // This is fine though. All we want is the checksums to be comparable.
    // uint64 instead of int would solve this problem but like this
    // it's better in line with java code.
    sum += posting._docId + posting._score;
  }
  return sum;
}
