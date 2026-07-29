// Copyright 2013, University of Freiburg,
// Chair of Algorithms and Data Structures.
// Author: Hannah Bast <bast@cs.uni-freiburg.de>.

import java.io.IOException;

/**
 * Print lengths of inverted lists.
 */
public class InvertedIndexMain {

  public static void main(String[] args) throws IOException {
    InvertedIndex invertedIndex = new InvertedIndex();
    if (args.length != 1) {
      System.out.println("Usage: java -jar InvertedIndexMain.jar <file>");
      System.exit(1);
    }
    invertedIndex.buildFromTextFile(args[0]);
    for (String word : invertedIndex.invertedLists.keySet()) {
      System.out.println(word + " "
          + invertedIndex.invertedLists.get(word).size());
    }
  }
}
