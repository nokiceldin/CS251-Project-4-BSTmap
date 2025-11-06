#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <random>

#include "bstmap.h"

using namespace std;
using namespace testing;

namespace {

class Random {
 private:
  static mt19937 rng;

 public:
  static void seed(int s) {
    Random::rng.seed(s);
  }

  /**
   * Generate a random integer in the range 0 (inclusive) to `max` (exclusive)
   */
  static int randInt(int max) {
    // Even though mt19937 is standardized, STL distributions aren't!
    // So, unfortunately, even though this is biased, we're forced to
    // do something like this. Technically uint32_fast_t isn't...
    // totally consistent across platforms? But within reason it works.
    return rng() % (max + 1);
  }
};

std::mt19937 Random::rng;

TEST(BSTMapCore, EmptyAfterConstructing) {
  BSTMap<int, string> map;
  EXPECT_THAT(map.empty(), Eq(true));
  EXPECT_THAT(map.size(), Eq(0));
}
TEST(BSTMapCore, InsertIncreaseTheSize) {
  BSTMap<int, string> map;
  map.insert(1, "A");

  EXPECT_THAT(map.empty(), Eq(false));
  EXPECT_THAT(map.size(), Eq(1));
}
TEST(BSTMapCore, InsertDuplicateShouldNotWork) {
  BSTMap<int, string> map;
  map.insert(1, "A");
  map.insert(1, "B");

  EXPECT_THAT(map.empty(), Eq(false));
  EXPECT_THAT(map.size(), Eq(1));
}
TEST(BSTMapCore, AtFindsKey) {
  BSTMap<int, string> map;
  map.insert(1, "A");
  map.insert(2, "B");

  EXPECT_THAT(map.at(1), Eq("A"));
  EXPECT_THAT(map.at(2), Eq("B"));
}
TEST(BSTMapCore, AtThrowsWhenThereIsNoKey) {
  BSTMap<int, string> map;
  map.insert(1, "A");

  EXPECT_THROW(map.at(2), out_of_range);
}
TEST(BSTMapCore, ContainsIsTrueForExisitingKey) {
  BSTMap<int, string> map;
  map.insert(111, "A");
  map.insert(222, "B");

  EXPECT_THAT(map.contains(111), Eq(true));
  EXPECT_THAT(map.contains(222), Eq(true));
}
TEST(BSTMapCore, ContainsIsFalseWhenKeyDoesntExist) {
  BSTMap<int, string> map;
  map.insert(111, "A");
  map.insert(222, "B");

  EXPECT_THAT(map.contains(11), Eq(false));
  EXPECT_THAT(map.contains(22), Eq(false));
}
TEST(BSTMapCore, ClearRemovesEverything) {
  BSTMap<int, string> map;
  map.insert(111, "A");
  map.insert(222, "B");

  EXPECT_THAT(map.size(), Eq(2));
  EXPECT_THAT(map.empty(), Eq(false));

  map.clear();

  EXPECT_THAT(map.size(), Eq(0));
  EXPECT_THAT(map.empty(), Eq(true));
}
TEST(BSTMapCore, ToString) {
  BSTMap<int, string> map;
  map.insert(111, "A");
  map.insert(222, "B");

  string expectedString = "111: A\n222: B\n";

  EXPECT_THAT(map.to_string(), Eq(expectedString));
}
TEST(BSTMapCore, CopyConstructorFromEmptyToEmpty) {
  BSTMap<int, string> map1;
  BSTMap<int, string> map2(map1);

  EXPECT_THAT(map2.size(), Eq(0));
  EXPECT_THAT(map2.empty(), Eq(true));
}
TEST(BSTMapCore, CopyConstructorCopiesAll) {
  BSTMap<int, string> map1;
  map1.insert(1, "A");
  map1.insert(2, "B");
  map1.insert(3, "C");
  map1.insert(4, "D");

  BSTMap<int, string> map2(map1);

  EXPECT_THAT(map2.size(), Eq(4));
  EXPECT_THAT(map2.empty(), Eq(false));
  EXPECT_THAT(map2.at(1), Eq("A"));
  EXPECT_THAT(map2.at(2), Eq("B"));
  EXPECT_THAT(map2.at(3), Eq("C"));
  EXPECT_THAT(map2.at(4), Eq("D"));
}
TEST(BSTMapCore, AssignmentOperatorOverwritingOldValues) {
  BSTMap<int, string> map1;
  map1.insert(1, "A");

  BSTMap<int, string> map2;
  map2.insert(2, "B");
  map2.insert(3, "C");

  map2 = map1;

  EXPECT_THAT(map2.size(), Eq(1));
  EXPECT_THAT(map2.at(1), Eq("A"));
  EXPECT_THAT(map2.contains(1), Eq(true));
  EXPECT_THAT(map2.contains(2), Eq(false));
}
TEST(BSTMapCore, AssignOfEmpty) {
  BSTMap<int, string> map1;
  map1.insert(1, "A");

  BSTMap<int, string> map2;
  EXPECT_THAT(map2.empty(), Eq(true));

  map2 = map1;

  EXPECT_THAT(map2.size(), Eq(1));
  EXPECT_THAT(map2.empty(), Eq(false));
  EXPECT_THAT(map2.at(1), Eq("A"));
  EXPECT_THAT(map2.contains(1), Eq(true));
}
TEST(BSTMapCore, AssignEmptyToEmpty) {
  BSTMap<int, string> map1;
  BSTMap<int, string> map2;

  map2 = map1;

  EXPECT_THAT(map2.size(), Eq(0));
  EXPECT_THAT(map2.empty(), Eq(true));
}
TEST(BSTMapCore, AssignmentOperatorSelfAssign) {
  BSTMap<int, string> map1;
  map1.insert(1, "A");
  auto& map2 = map1;
  map1 = map2;

  map1.at(1) = "B";
  EXPECT_THAT(map1.at(1), Eq("B"));
  EXPECT_THAT(map1.size(), Eq(1));
  EXPECT_THAT(map1.contains(1), Eq(true));
}
/*------------------------------------------------------*/
// Augmented TESTS
TEST(BSTMapAugmented, RemoveMinThrowsOnEmpty) {
  BSTMap<int, string> map;
  EXPECT_THROW(map.remove_min(), runtime_error);
}
TEST(BSTMapAugmented, RemoveMinRemovesRoot) {
  BSTMap<int, string> map;
  map.insert(1, "A");

  pair<int, string> result = map.remove_min();
  EXPECT_THAT(result.first, Eq(1));
  EXPECT_THAT(result.second, Eq("A"));
  EXPECT_THAT(map.empty(), Eq(true));
}
TEST(BSTMapAugmented, RemoveMinRemovesSmallest) {
  BSTMap<int, string> map;
  map.insert(1, "A");
  map.insert(2, "B");
  map.insert(3, "C");
  map.insert(4, "D");
  EXPECT_THAT(map.size(), Eq(4));

  pair<int, string> result = map.remove_min();

  EXPECT_THAT(result.first, Eq(1));
  EXPECT_THAT(result.second, Eq("A"));
  EXPECT_THAT(map.contains(1), Eq(false));
  EXPECT_THAT(map.contains(2), Eq(true));
  EXPECT_THAT(map.contains(3), Eq(true));
  EXPECT_THAT(map.contains(4), Eq(true));
  EXPECT_THAT(map.size(), Eq(3));
}
TEST(BSTMapAugmented, RemoveMinKeepsChildrenIntact) {
  BSTMap<int, string> map;
  map.insert(1, "A");
  map.insert(2, "B");
  map.insert(3, "C");
  map.insert(4, "D");

  pair<int, string> removed = map.remove_min();

  EXPECT_THAT(removed.first, Eq(1));
  EXPECT_THAT(removed.second, Eq("A"));

  EXPECT_THAT(map.contains(2), Eq(true));
  EXPECT_THAT(map.contains(3), Eq(true));
  EXPECT_THAT(map.contains(1), Eq(false));

  EXPECT_THAT(map.size(), Eq(3));
}
TEST(BSTMapAugmented, RemoveMinKeepsAllDescendantsOfMin) {
  BSTMap<int, string> map;
  map.insert(5, "A");
  map.insert(4, "B");
  map.insert(1, "C");
  map.insert(2, "D");
  map.insert(3, "E");

  EXPECT_THAT(map.size(), Eq(5));

  pair<int, string> removed = map.remove_min();

  EXPECT_THAT(removed.first, Eq(1));
  EXPECT_THAT(removed.second, Eq("C"));

  EXPECT_THAT(map.contains(2), Eq(true));
  EXPECT_THAT(map.contains(3), Eq(true));
  EXPECT_THAT(map.contains(4), Eq(true));
  EXPECT_THAT(map.contains(5), Eq(true));
  EXPECT_THAT(map.contains(1), Eq(false));
  EXPECT_THAT(map.size(), Eq(4));

  map.begin();
  string value;
  int key;
  bool result = map.next(key, value);

  EXPECT_THAT(result, Eq(true));
  EXPECT_THAT(key, Eq(2));
  EXPECT_THAT(value, Eq("D"));

  EXPECT_THAT(map.at(2), Eq("D"));
}
TEST(BSTMapAugmented, RemoveMinKeepsRightChild) {
  BSTMap<int, string> map;
  map.insert(1, "A");
  map.insert(2, "B");
  map.insert(3, "C");

  auto removed = map.remove_min();

  EXPECT_THAT(map.contains(2), Eq(true));
  EXPECT_THAT(map.contains(3), Eq(true));
  EXPECT_THAT(map.contains(1), Eq(false));

  EXPECT_THAT(map.empty(), Eq(false));
}
TEST(BSTMapAugmented, EqualityReturnsFalse) {
  BSTMap<int, string> map;
  map.insert(1, "A");
  map.insert(2, "B");
  map.insert(3, "C");
  map.insert(4, "D");

  BSTMap<int, string> newMap;
  newMap.insert(7, "U");
  newMap.insert(8, "H");
  newMap.insert(9, "L");

  EXPECT_THAT(map == newMap, Eq(false));
  EXPECT_THAT(newMap == map, Eq(false));
}
TEST(BSTMapAugmented, EqualityChecksKeysAndValues) {
  BSTMap<int, string> map;
  map.insert(1, "A");
  map.insert(2, "B");
  map.insert(3, "C");

  BSTMap<int, string> newMap;
  newMap.insert(1, "A");
  newMap.insert(2, "RAND");
  newMap.insert(3, "C");

  EXPECT_THAT(map == newMap, Eq(false));
  EXPECT_THAT(newMap == map, Eq(false));

  BSTMap<int, string> sameMap;
  sameMap.insert(1, "A");
  sameMap.insert(2, "B");
  sameMap.insert(3, "C");

  EXPECT_THAT(sameMap == map, Eq(true));
  EXPECT_THAT(map == sameMap, Eq(true));
}
TEST(BSTMapAugmented, BeginPointsToTheSmallestKey) {
  BSTMap<int, string> map;
  map.insert(1, "A");
  map.insert(2, "B");
  map.insert(3, "C");
  map.insert(4, "D");

  map.begin();
  string value;
  int key;
  bool result = map.next(key, value);

  EXPECT_THAT(result, Eq(true));
  EXPECT_THAT(key, Eq(1));
  EXPECT_THAT(value, Eq("A"));
}
TEST(BSTMapAugmented, BeginStartsAtMinimumRoot) {
  BSTMap<int, string> map;
  map.insert(2, "B");
  map.insert(3, "C");
  map.insert(1, "A");
  map.insert(4, "D");

  map.begin();
  string value;
  int key;
  bool result = map.next(key, value);

  EXPECT_THAT(result, Eq(true));
  EXPECT_THAT(key, Eq(1));
  EXPECT_THAT(value, Eq("A"));
}
TEST(BSTMapAugmented, BeginAndNextWorkForEmptyTree) {
  BSTMap<int, string> map;

  map.begin();
  string value;
  int key;
  bool result = map.next(key, value);

  EXPECT_THAT(result, Eq(false));
}
TEST(BSTMapAugmented, BeginStartsAtSmallestAndResets) {
  BSTMap<int, string> map;
  map.insert(1, "A");
  map.insert(2, "B");
  map.insert(3, "C");
  map.insert(4, "D");

  map.begin();
  string value;
  int key;
  bool result = map.next(key, value);

  EXPECT_THAT(result, Eq(true));
  EXPECT_THAT(key, Eq(1));
  EXPECT_THAT(value, Eq("A"));

  result = map.next(key, value);
  EXPECT_THAT(result, Eq(true));
  EXPECT_THAT(key, Eq(2));
  EXPECT_THAT(value, Eq("B"));

  map.begin();
  result = map.next(key, value);
  EXPECT_THAT(result, Eq(true));
  EXPECT_THAT(key, Eq(1));
  EXPECT_THAT(value, Eq("A"));
}
TEST(BSTMapAugmented, NextDoesNotSkipAnyNodes) {
  BSTMap<int, string> map;
  map.insert(1, "A");
  map.insert(2, "B");
  map.insert(3, "C");

  map.begin();
  string value;
  int key;

  bool result1 = map.next(key, value);
  EXPECT_THAT(result1, Eq(true));
  EXPECT_THAT(key, Eq(1));

  bool result2 = map.next(key, value);
  EXPECT_THAT(result2, Eq(true));
  EXPECT_THAT(key, Eq(2));

  bool result3 = map.next(key, value);
  EXPECT_THAT(result3, Eq(true));
  EXPECT_THAT(key, Eq(3));

  bool result4 = map.next(key, value);
  EXPECT_THAT(result4, Eq(false));
}
TEST(BSTMapAugmented, NextDoesNotRevisitSameNodes) {
  BSTMap<int, string> map;
  map.insert(1, "A");
  map.insert(2, "B");

  map.begin();
  string value;
  int key;

  bool result1 = map.next(key, value);
  EXPECT_THAT(result1, Eq(true));
  EXPECT_THAT(key, Eq(1));

  bool result2 = map.next(key, value);
  EXPECT_THAT(result2, Eq(true));
  EXPECT_THAT(key, Eq(2));

  bool result3 = map.next(key, value);
  EXPECT_THAT(result3, Eq(false));
}
TEST(BSTMapAugmented, RemoveMinExtra) {
  BSTMap<int, string> map;
  map.insert(1, "A");
  map.insert(2, "B");
  map.insert(3, "C");

  EXPECT_THAT(map.size(), Eq(3));
  auto removed = map.remove_min();
  EXPECT_THAT(removed.first, Eq(1));
  EXPECT_THAT(removed.second, Eq("A"));

  EXPECT_THAT(map.contains(2), Eq(true));
  EXPECT_THAT(map.contains(3), Eq(true));
  EXPECT_THAT(map.contains(1), Eq(false));
  EXPECT_THAT(map.size(), Eq(2));
}
TEST(BSTMapAugmented, EqualityFailsSizesAreDifferentButPairsMatch) {
  BSTMap<int, string> map;
  map.insert(1, "A");
  map.insert(2, "B");

  BSTMap<int, string> newMap;
  newMap.insert(1, "A");
  newMap.insert(2, "B");
  newMap.insert(3, "C");

  EXPECT_THAT(map == newMap, Eq(false));
  EXPECT_THAT(newMap == map, Eq(false));
}
TEST(BSTMapAugmented, NextVisitsAllNodes) {
  BSTMap<int, string> map;

  int keys[7] = {4, 2, 6, 1, 3, 5, 7};
  for (int i = 0; i < 7; i++) {
    map.insert(keys[i], string(1, 'a' + keys[i]));
  }
  map.begin();
  int key;
  string value;

  int seen[10];
  int n = 0;

  while (map.next(key, value)) {
    seen[n++] = key;
  }

  int expect[7] = {1, 2, 3, 4, 5, 6, 7};

  EXPECT_THAT(n, Eq(7));
  for (int i = 0; i < 7; i++) {
    EXPECT_THAT(seen[i], Eq(expect[i]));
  }
}

// Erase
TEST(BSTMapErase, EraseThrowsWhenKeyIsMissing) {
  BSTMap<int, string> map;
  map.insert(2, "B");
  map.insert(1, "A");
  map.insert(3, "C");

  EXPECT_THROW(map.erase(99), out_of_range);
  EXPECT_THAT(map.size(), Eq(3));
}
TEST(BSTMapErase, EraseKeepsDescendants) {
  BSTMap<int, string> map;
  map.insert(5, "E");
  map.insert(2, "B");
  map.insert(4, "D");
  map.insert(3, "C");

  string removed = map.erase(2);
  EXPECT_THAT(removed, Eq("B"));

  EXPECT_THAT(map.contains(4), Eq(true));
  EXPECT_THAT(map.contains(5), Eq(true));
  EXPECT_THAT(map.contains(3), Eq(true));
  EXPECT_THAT(map.contains(2), Eq(false));
  EXPECT_THAT(map.size(), Eq(3));

  map.begin();
  int key;
  string value;
  bool result = map.next(key, value);
  EXPECT_THAT(result, Eq(true));
  EXPECT_THAT(key, Eq(3));

  result = map.next(key, value);
  EXPECT_THAT(result, Eq(true));
  EXPECT_THAT(key, Eq(4));

  result = map.next(key, value);
  EXPECT_THAT(result, Eq(true));
  EXPECT_THAT(key, Eq(5));

  result = map.next(key, value);
  EXPECT_THAT(result, Eq(false));
}
TEST(BSTMapErase, EraseRootWithNoChildren) {
  BSTMap<int, string> map;
  map.insert(2, "B");

  string removed = map.erase(2);
  EXPECT_THAT(removed, Eq("B"));
  EXPECT_THAT(map.empty(), Eq(true));
  EXPECT_THAT(map.size(), Eq(0));
  EXPECT_THROW(map.at(2), out_of_range);
}
TEST(BSTMapErase, EraseTwoChildren) {
  BSTMap<int, string> map;
  map.insert(6, "f");
  map.insert(3, "c");
  map.insert(9, "i");
  map.insert(7, "g");
  map.insert(8, "h");
  map.insert(10, "j");

  string removed = map.erase(6);
  EXPECT_THAT(removed, Eq("f"));

  EXPECT_THAT(map.contains(6), Eq(false));
  EXPECT_THAT(map.contains(7), Eq(true));
  EXPECT_THAT(map.contains(8), Eq(true));
  EXPECT_THAT(map.contains(9), Eq(true));
  EXPECT_THAT(map.contains(10), Eq(true));
  EXPECT_THAT(map.size(), Eq(5));

  map.begin();
  int key;
  string value;
  bool result = map.next(key, value);

  EXPECT_THAT(result, Eq(true));
  EXPECT_THAT(key, Eq(3));

  result = map.next(key, value);
  EXPECT_THAT(result, Eq(true));
  EXPECT_THAT(key, Eq(7));

  result = map.next(key, value);
  EXPECT_THAT(result, Eq(true));
  EXPECT_THAT(key, Eq(8));

  result = map.next(key, value);
  EXPECT_THAT(result, Eq(true));
  EXPECT_THAT(key, Eq(9));

  result = map.next(key, value);
  EXPECT_THAT(result, Eq(true));
  EXPECT_THAT(key, Eq(10));

  result = map.next(key, value);
  EXPECT_THAT(result, Eq(false));
}
TEST(BSTMapErase, EraseTwoChildrenSucessorNotRight) {
  BSTMap<int, string> map;
  map.insert(6, "f");
  map.insert(3, "c");
  map.insert(9, "i");
  map.insert(7, "g");
  map.insert(8, "h");

  string removed = map.erase(6);
  EXPECT_THAT(removed, Eq("f"));

  EXPECT_THAT(map.contains(6), Eq(false));
  EXPECT_THAT(map.contains(7), Eq(true));
  EXPECT_THAT(map.contains(8), Eq(true));
  EXPECT_THAT(map.contains(9), Eq(true));
  EXPECT_THAT(map.size(), Eq(4));

  map.begin();
  int key;
  string value;
  bool result = map.next(key, value);

  EXPECT_THAT(result, Eq(true));
  EXPECT_THAT(key, Eq(3));

  result = map.next(key, value);
  EXPECT_THAT(result, Eq(true));
  EXPECT_THAT(key, Eq(7));

  result = map.next(key, value);
  EXPECT_THAT(result, Eq(true));
  EXPECT_THAT(key, Eq(8));

  result = map.next(key, value);
  EXPECT_THAT(result, Eq(true));
  EXPECT_THAT(key, Eq(9));

  result = map.next(key, value);
  EXPECT_THAT(result, Eq(false));
}

}  // namespace
