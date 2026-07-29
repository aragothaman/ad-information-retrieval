// Copyright 2013, University of Freiburg,
// Chair of Algorithms and Data Structures.
// Author: Björn Buchhold <buchholb>

#include <boost/asio.hpp>
#include <string>
#include <vector>
#include <iostream>
#include <fstream>
#include <sstream>
#include <algorithm>

#include "./SearchServer.h"

using boost::asio::ip::tcp;
using std::string;
using std::vector;

SearchServer::SearchServer(uint16_t port)
: _port(port), _io_service(), _acceptor(_io_service,
        tcp::endpoint(tcp::v4(), _port)) {
}

// _____________________________________________________________________________
void SearchServer::run() {
  while (true) {
    try {
      std::cout << "Waiting for query at port " << _port << " ..." << std::endl;
      tcp::socket client(_io_service);
      _acceptor.accept(client);
      // Get the request string.
      std::vector<char> requestBuffer(1000);
      boost::system::error_code read_error;
      client.read_some(boost::asio::buffer(requestBuffer), read_error);
      std::string request(requestBuffer.size(), 0);
      std::copy(requestBuffer.begin(), requestBuffer.end(), request.begin());
      size_t pos = request.find('\r');
      if (pos != std::string::npos) { request.resize(pos); }
      std::cout << "Request string is \"" << request << "\"" << std::endl;
      string response = getHttpResponse(request);
      boost::system::error_code write_error;
      boost::asio::write(client, boost::asio::buffer(response),
          boost::asio::transfer_all(), write_error);
    }
    catch(const std::exception& e) {
      std::cerr << e.what() << std::endl;
    }
  }
}

// _____________________________________________________________________________
string SearchServer::getDummyResult(const string& query) const {
  return "query was: " + query;
}

// _____________________________________________________________________________
string SearchServer::getHttpResponse(const string& request) const {
  // Answer string. If requests starts with ?, consider as query. Otherwise
  // look for that file on the file system.
  string contentString = "Go away!\n";
  std::cout << "Answer is: " << contentString << std::endl;

  return contentString;
}

// ____________________________________________________________________________
bool SearchServer::startsWith(const string& text, const char* prefix,
    size_t prefixSize) {
  if (prefixSize > text.size()) {
    return false;
  }
  for (size_t i = 0; i < prefixSize; ++i) {
    if (text[i] != prefix[i]) {
      return false;
    }
  }
  return true;
}
// ____________________________________________________________________________
bool SearchServer::startsWith(const string& text, const string& prefix) {
  return startsWith(text, prefix.data(), prefix.size());
}
// ____________________________________________________________________________
bool SearchServer::startsWith(const string& text, const char* prefix) {
  return startsWith(text, prefix, std::char_traits<char>::length(prefix));
}

// ____________________________________________________________________________
bool SearchServer::endsWith(const string& text, const char* suffix,
    size_t suffixSize) {
  if (suffixSize > text.size()) {
    return false;
  }
  for (size_t i = 0; i < suffixSize; ++i) {
    if (text[text.size() - (i + 1)] != suffix[suffixSize - (i + 1)]) {
      return false;
    }
  }
  return true;
}
// ____________________________________________________________________________
bool SearchServer::endsWith(const string& text, const string& suffix) {
  return endsWith(text, suffix.data(), suffix.size());
}
// ____________________________________________________________________________
bool SearchServer::endsWith(const string& text, const char* suffix) {
  return endsWith(text, suffix, std::char_traits<char>::length(suffix));
}

// ____________________________________________________________________________
vector<string> SearchServer::split(const string& orig, const char sep) {
  vector<string> res;
  if (orig.size() > 0) {
    size_t from = 0;
    size_t sepIndex = orig.find(sep);
    while (sepIndex != string::npos) {
      res.push_back(orig.substr(from, sepIndex - from));
      from = sepIndex + 1;
      sepIndex = orig.find(sep, from);
    }
    res.push_back(orig.substr(from));
  }
  return res;
}
