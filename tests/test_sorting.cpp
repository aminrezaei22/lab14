#include <gtest/gtest.h>

#include <string>

#include "sorting.h"

namespace {

ScoreEntry entry(const std::string &name, int score) {
  return ScoreEntry{name, score, "test"};
}

bool is_sorted_by_score(const ScoreEntry *data, int count) {
  for (int i = 1; i < count; ++i) {
    if (data[i - 1].score < data[i].score) {
      return false;
    }
  }
  return true;
}

} // namespace

// ---- provided ---------------------------------------------------------------

TEST(SortingTest, SelectionSortPutsHighScoresFirst) {
  ScoreEntry data[5] = {entry("a", 30), entry("b", 90), entry("c", 10),
                        entry("d", 70), entry("e", 50)};
  long comparisons = 0;
  selection_sort(data, 5, score_descending, comparisons);
  EXPECT_TRUE(is_sorted_by_score(data, 5));
  EXPECT_EQ(data[0].name, "b");
  EXPECT_EQ(data[4].name, "c");
  EXPECT_EQ(comparisons, 10); // 5 * 4 / 2, whatever the input
}

TEST(SortingTest, LinearSearchFindsTheFirstMatchAndCounts) {
  const ScoreEntry data[4] = {entry("ann", 1), entry("bob", 2),
                              entry("cy", 3), entry("bob", 4)};
  long comparisons = 0;
  EXPECT_EQ(linear_search_name(data, 4, "bob", comparisons), 1);
  EXPECT_EQ(comparisons, 2);
  comparisons = 0;
  EXPECT_EQ(linear_search_name(data, 4, "zed", comparisons), -1);
  EXPECT_EQ(comparisons, 4);
}

// ---- yours: add two more here (Task 7) ------------------------------------

TEST(SortingTest, EmptyArrayMakesNoComparisons) {
  ScoreEntry data[1] = {entry("ann", 5)};
  long comparisons = 0;
  selection_sort(data, 0, score_descending, comparisons);
  insertion_sort(data, 0, score_descending, comparisons);
  EXPECT_EQ(linear_search_name(data, 0, "ann", comparisons), -1);
  EXPECT_EQ(binary_search_name(data, 0, "ann", comparisons), -1);
  EXPECT_EQ(comparisons, 0);
  EXPECT_EQ(data[0].name, "ann");
}

TEST(SortingTest, InsertionSortKeepsDuplicateScoresInOrder) {
  ScoreEntry data[5] = {entry("a", 50), entry("b", 70), entry("c", 50),
                        entry("d", 90), entry("e", 70)};
  long comparisons = 0;
  insertion_sort(data, 5, score_descending, comparisons);
  EXPECT_TRUE(is_sorted_by_score(data, 5));
  EXPECT_EQ(data[0].name, "d");
  EXPECT_EQ(data[1].name, "b");
  EXPECT_EQ(data[2].name, "e");
  EXPECT_EQ(data[3].name, "a");
  EXPECT_EQ(data[4].name, "c");
  EXPECT_EQ(comparisons, 8);
}

TEST(SortingTest, BinarySearchWorksForSizesZeroToEight) {
  const ScoreEntry data[8] = {entry("ann", 1), entry("bob", 2),
                              entry("cy", 3),  entry("dee", 4),
                              entry("eve", 5), entry("fay", 6),
                              entry("gus", 7), entry("hal", 8)};
  for (int count = 0; count <= 8; ++count) {
    long comparisons = 0;
    for (int i = 0; i < count; ++i) {
      EXPECT_EQ(binary_search_name(data, count, data[i].name, comparisons), i);
    }
    EXPECT_EQ(binary_search_name(data, count, "aaa", comparisons), -1);
    EXPECT_EQ(binary_search_name(data, count, "dan", comparisons), -1);
    EXPECT_EQ(binary_search_name(data, count, "zed", comparisons), -1);
  }
}
