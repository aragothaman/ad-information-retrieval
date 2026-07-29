// Copyright 2015, University of Freiburg,
// Chair of Algorithms and Data Structures.
// Author: Björn Buchhold <buchhold>.

#include <gtest/gtest.h>
#include "./InvertedIndex.h"


// _____________________________________________________________________________
TEST(InvertedIndexTest, readFromFile) {
  InvertedIndex ii;
  ii.readFromFile("example.txt");
  ASSERT_EQ(4, ii._invertedLists.size());
  ASSERT_EQ(1, ii._invertedLists["docum"][0]);
  ASSERT_EQ(2, ii._invertedLists["docum"][1]);
  ASSERT_EQ(3, ii._invertedLists["docum"][2]);
  ASSERT_EQ(1, ii._invertedLists["first"][0]);
  ASSERT_EQ(2, ii._invertedLists["second"][0]);
  ASSERT_EQ(3, ii._invertedLists["third"][0]);
}

