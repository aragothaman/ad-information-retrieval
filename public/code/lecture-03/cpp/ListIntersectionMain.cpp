// Copyright 2015, University of Freiburg,
// Chair of Algorithms and Data Structures.
// Author: Björn Buchhold <buchhold>.

#include <sys/time.h>
#include <iomanip>
#include <iostream>
#include <string>
#include <sstream>
#include <vector>
#include "./ListIntersection.h"

int main(int argc, char **argv) {
  if (argc < 3) {
    std::cerr << "Usage ./IntersectPerformanceMain ../postinglists/*"
      " (just pass lists as args)\n";
    exit(1);
  }

  ListIntersection li;
  std::cout << std::setprecision(2) << std::fixed;

  vector<ListIntersection::PostingList> lists;
  vector<string> listNames;
  for (size_t i = 1; i < size_t(argc); ++i) {
    string fn = argv[i];
    std::cout << "Reading list: " << fn << " ... " << std::flush;
    size_t from = fn.rfind('/') + 1;
    listNames.emplace_back(fn.substr(from, fn.find('.', from) - from));
    // Duplicate postings so that each list is repeated
    // 100 times. Each repetition (i = 0 to 99)
    // gets an added docId offset of 20000 * i .
    lists.emplace_back(li.readPostingListAscii(fn, 200000, 100));
    std::cout << " done." << std::endl;
  }

  std::cout << "Got " << lists.size() << " lists." << std::endl;
  std::cout << "Thus, there will be  " <<
  lists.size() * (lists.size() - 1) / 2 << " intersects." << std::endl;


  struct timeval start, end;

  for (size_t i = 0; i < lists.size() - 1; ++i) {
    for (size_t j = i + 1; j < lists.size(); ++j) {
      std::cout << "\nintersect between lists "
                << listNames[i] << " and "
                << listNames[j] << "\n";
      double sumTimeMs = 0.0;
      int checksum = 0;
      size_t resSize = 0;
      for (size_t n = 0; n < 10; ++n) {
        gettimeofday(&start, NULL);
        auto res = li.intersectBaseline(lists[i], lists[j]);
        gettimeofday(&end, NULL);
        sumTimeMs += ((end.tv_sec - start.tv_sec) * 1000000
                        + (end.tv_usec - start.tv_usec)) / 1000.0;
        if (n == 0) {
          checksum = li.checksum(res);
          resSize = res.size();
        }
      }
      std::cout << "Average time: " << sumTimeMs / 10 << "ms - ";
      std::cout << "Result size: " << resSize << " - ";
      std::cout << "Checksum: " << checksum << std::endl;
    }
  }
}


