// Copyright 2015, University of Freiburg,
// Chair of Algorithms and Data Structures.
// Author: Björn Buchhold <buchhold>.

#ifndef SHEET_03_LISTINTERSECTION_H
#define SHEET_03_LISTINTERSECTION_H

#include <unordered_map>
#include <string>
#include <vector>

#include "./Posting.h"

using std::string;
using std::vector;

// A simple inverted index, as explained in the lecture.
class ListIntersection {
  public:
  typedef vector<Posting> PostingList;

  PostingList readPostingListAscii(const string& fileName,
      size_t N, size_t repeatTimes) const;

  PostingList intersectBaseline(const PostingList& a,
                                const PostingList& b) const;

  int checksum(const PostingList& list) const;
};

#endif  // SHEET_03_LISTINTERSECTION_H
