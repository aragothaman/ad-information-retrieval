"""
Copyright 2015 University of Freiburg
Hannah Bast <bast@cs.uni-freiburg.de>
"""

import re
import sys
import numpy
import numpy.linalg


class InvertedIndex:
    """ A simple inverted index, as explained in the lecture. """

    def __init__(self):
        """ Create an empty inverted index. """

        self.inverted_lists = dict()
        self.terms = []
        self.num_terms = 0
        self.num_docs = 0

    def read_from_file(self, file_name):
        """
        Construct inverted index from given file. The format is one record per
        line.

        >>> ii = InvertedIndex()
        >>> ii.read_from_file("example.txt")
        >>> ii.num_terms, ii.num_docs
        (4, 6)
        >>> ii.terms
        ['internet', 'web', 'surfing', 'beach']
        >>> sorted(ii.inverted_lists.items())
        [('beach', [4, 5, 6]), ('internet', [1, 2, 4]), ('surfing', [1, 2, 3, 4, 4, 5, 6]), ('web', [1, 3, 4])]
        """

        with open(file_name) as file:
            doc_id = 0
            for line in file:
                doc_id += 1
                for term in re.split("\W+", line):
                    term = term.lower()
                    if len(term) > 0:
                        """ If word seen for first time, create empty inverted
                        list for it. """
                        if term not in self.inverted_lists:
                            self.terms.append(term)
                            self.inverted_lists[term] = list()
                        self.inverted_lists[term].append(doc_id)
            self.num_docs = doc_id
            self.num_terms = len(self.inverted_lists)

    def build_td_matrix(self):
        """
        Build the term-document matrix from the (already built) inverted index.

        TODO: for ES8, you *must* use sparse matrices (scipy.sparse.csr_matrix,
        see code from slide 15 from the lecture). Otherwise you will run out
        of memory or our computations will run forever. Also make sure that you
        consider only the m most frequent terms (just sort the inverted lists
        by their size), where m is a parameter to play with.
        """
        A = numpy.zeros((self.num_terms, self.num_docs))
        for i, term in enumerate(self.terms):
            for doc_id in self.inverted_lists[term]:
                A[i, doc_id - 1] += 1
        return A

if __name__ == "__main__":
    if len(sys.argv) != 3:
        print("Usage: python3 inverted_index.py <file> <k>")
        sys.exit()
    file_name = sys.argv[1]
    k = int(sys.argv[2])
    ii = InvertedIndex()
    ii.read_from_file(file_name)
    A = ii.build_td_matrix()
    numpy.set_printoptions(formatter={"float":lambda x : "%5.1f" % x})
    print("Original term-document matrix and query")
    print(A)
    q = numpy.array([0, 1, 1, 0])
    print(q)
    print()
    scores = q.dot(A)
    print(scores) 
    print()
    """ TODO: For ES8, import scipy.sparse.linalg and call scipy.sparse.linalg.
    svds(A, k), where k is the rank of the approximation. """
    U, S, V = numpy.linalg.svd(A)
    S = numpy.diag(S)
    # print(U)
    # print(S)
    # print(V)
    Uk = U[:, 0:k]
    Sk = S[0:k, 0:k]
    Vk = V[0:k, :]
    Ak = Uk.dot(Sk).dot(Vk)
    print("Rank-%d approximation" % k)
    print(Ak)
    print()
    print("Representation in %d-dimensional space" %k )
    print(Vk)
    print()
    scores1 = q.dot(Ak)
    print(scores1) 
    qk = q.dot(Uk).dot(Sk)
    scores2 = qk.dot(Vk)
    print(scores2) 
    print()
    print("Term-term association matrix T")
    T = Uk.dot(numpy.transpose(Uk))
    print(T)
    print()
