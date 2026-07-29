// Copyright 2013, University of Freiburg,
// Chair of Algorithms and Data Structures.
// Author: Hannah Bast <bast@cs.uni-freiburg.de>.

import java.util.TreeMap;
import java.util.ArrayList;
import org.junit.Test;
import org.junit.Assert;
import java.io.IOException;

/**
 * One unit test for each non-trivial method in the InvertedIndex class.
 */
public class InvertedIndexTest {

  @Test
  public void buildFromTextFile() throws IOException {
    InvertedIndex ii = new InvertedIndex();
    ii.buildFromTextFile("example.txt");
    // Note 1: convert to tree map to have a deterministic order (order for hash
    // map may vary from machine to machine and even from run to run).
    // Note 2: we still use HashMap map in the main class, because it is more
    // efficient than TreeMap. For the unit test, efficiency does not matter.
    TreeMap<String, ArrayList<Integer>> invertedLists =
      new TreeMap<String, ArrayList<Integer>>(ii.invertedLists);
    Assert.assertEquals(
        "[docum=[1, 2, 3], first=[1], second=[2], third=[3]]",
        invertedLists.entrySet().toString());
  }
}
