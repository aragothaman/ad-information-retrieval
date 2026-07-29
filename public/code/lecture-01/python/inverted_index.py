"""
Copyright 2015 University of Freiburg
Hannah Bast <bast@cs.uni-freiburg.de>
"""

import re
import sys


class InvertedIndex:
    """ A simple inverted index, as explained in the lecture. """

    def __init__(self):
        """ Create an empty inverted index. """

        self.inverted_lists = dict()

    def read_from_file(self, file_name):
        """
        Construct inverted index from given file. The format is one record per
        line.

        >>> ii = InvertedIndex()
        >>> ii.read_from_file("example.txt")
        >>> sorted(ii.inverted_lists.items())
        [('docum', [1, 2, 3]), ('first', [1]), ('second', [2]), ('third', [3])]
        """

        with open(file_name) as file:
            doc_id = 0
            for line in file:
                doc_id += 1
                for word in re.split("\W+", line):
                    word = word.lower()
                    if len(word) > 0:
                        """ If word seen for first time, create empty inverted
                        list for it. """
                        if word not in self.inverted_lists:
                            self.inverted_lists[word] = list()
                        self.inverted_lists[word].append(doc_id)

if __name__ == "__main__":
    if len(sys.argv) != 2:
        print("Usage: python3 inverted_index.py <file>")
        sys.exit()
    file_name = sys.argv[1]
    ii = InvertedIndex()
    ii.read_from_file(file_name)
    for word, inverted_list in ii.inverted_lists.items():
        print("%s %d" % (word, len(inverted_list)))
