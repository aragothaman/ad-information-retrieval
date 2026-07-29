// Copyright 2013, University of Freiburg,
// Chair of Algorithms and Data Structures.
// Author: Björn Buchhold <buchholb>

#ifndef CODE_LECTURE_06_CPP_SEARCHSERVER_H_
#define CODE_LECTURE_06_CPP_SEARCHSERVER_H_

#include <boost/asio.hpp>
#include <iostream>
#include <string>
#include <vector>


using std::string;
using std::vector;

class SearchServer {
  public:
  explicit SearchServer(uint16_t port);
  void run();


  private:
  string getDummyResult(const string& query) const;
  string getHttpResponse(const string& request) const;

  uint16_t _port;
  boost::asio::io_service _io_service;
  boost::asio::ip::tcp::acceptor _acceptor;

  // UTILITY STUFF (should actually be in its own class):

  // Safe startWith function. Returns true iff prefix is a
  // prefix of text. Using a larger pattern than text.size()
  // will return false. Case sensitive.
  static bool startsWith(const string& text, const char* prefix,
      size_t patternSize);
  static bool startsWith(const string& text, const string& prefix);
  static bool startsWith(const string& text, const char* prefix);
  // Safe endsWith function. Returns true iff suffix is a
  // prefix of text. Using a larger pattern than text.size()
  // will return false. Case sensitive.
  static bool endsWith(const string& text, const char* suffix,
      size_t patternSize);
  static bool endsWith(const string& text, const string& suffix);
  static bool endsWith(const string& text, const char* suffix);
  // Splits a string at the separator, kinda like python.
  static vector<string> split(const string& orig, const char sep);
};

#endif  // CODE_LECTURE_06_CPP_SEARCHSERVER_H_
