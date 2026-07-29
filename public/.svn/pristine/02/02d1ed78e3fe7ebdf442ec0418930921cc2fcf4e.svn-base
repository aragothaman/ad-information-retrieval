// Copyright 2013, University of Freiburg,
// Chair of Algorithms and Data Structures.
// Author: Björn Buchhold <buchholb>

#ifndef SHEET_03_POSTING_H_
#define SHEET_03_POSTING_H_

// Can be changed depending on collection size.
typedef int DocId;  // use signed int so that a switch to java is easy
typedef int Score;  // use signed int so that a switch to java is easy

class Posting {
  public:
  DocId _docId;
  Score _score;

  Posting()
  : _docId(), _score() { }

  Posting(DocId docId, Score score)
  :_docId(docId), _score(score) { }

  bool operator<(const Posting& other) const {
    return _docId < other._docId;
  }
};

// Comparator to compare postings by score.
class ScoreCompare {
  public:
  bool operator()(const Posting& lhs, const Posting& rhs) const {
    if (lhs._score == rhs._score)  {
      return lhs._docId < rhs._docId;
    }
    return lhs._score > rhs._score;
  }
};

#endif  // EXERCISE_SHEET_03_POSTING_H_
