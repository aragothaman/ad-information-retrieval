// Copyright 2015, University of Freiburg,
// Chair of Algorithms and Data Structures.
// Author: Björn Buchhold <buchhold>.

#include <gtest/gtest.h>
#include "./ListIntersection.h"



// _____________________________________________________________________________
TEST(ListIntersectionTest, intersectBaseline) {
  ListIntersection li;
  ListIntersection::PostingList empty;
  ListIntersection::PostingList a;
  a.emplace_back(Posting(0, 1));
  a.emplace_back(Posting(1, 1));
  a.emplace_back(Posting(2, 1));
  a.emplace_back(Posting(3, 1));

  ListIntersection::PostingList b;
  b.emplace_back(Posting(2, 2));
  b.emplace_back(Posting(4, 4));

  ListIntersection::PostingList c;
  c.emplace_back(Posting(3, 3));


  ASSERT_EQ(size_t(0), li.intersectBaseline(empty, a).size());
  ASSERT_EQ(size_t(0), li.intersectBaseline(a, empty).size());

  ASSERT_EQ(size_t(1), li.intersectBaseline(a, b).size());
  ASSERT_EQ(size_t(1), li.intersectBaseline(b, a).size());
  ASSERT_EQ(2, li.intersectBaseline(a, b)[0]._docId);
  ASSERT_EQ(3, li.intersectBaseline(a, b)[0]._score);

  ASSERT_EQ(size_t(1), li.intersectBaseline(a, c).size());
  ASSERT_EQ(size_t(1), li.intersectBaseline(c, a).size());
  ASSERT_EQ(3, li.intersectBaseline(a, c)[0]._docId);
  ASSERT_EQ(4, li.intersectBaseline(a, c)[0]._score);
}

