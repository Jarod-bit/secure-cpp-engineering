// CS 405 - Google Test collection unit tests
// Completed starter file: 11 assigned test implementations plus 2 original tests.
// The 2 original starter tests are also retained (15 runnable tests total).

// Use the Visual Studio precompiled header when the project supplies it.
#include "pch.h"
#include <gtest/gtest.h>

#include <algorithm>
#include <cassert>
#include <cstdlib>
#include <ctime>
#include <memory>
#include <stdexcept>
#include <vector>

// The global test environment setup and tear down.
// Original starter code preserved.
class Environment : public ::testing::Environment
{
public:
  ~Environment() override {}

  void SetUp() override
  {
    // Initialize random seed.
    srand(time(nullptr));
  }

  void TearDown() override {}
};

// Shared fixture: each test gets a fresh vector, preventing test interference.
// Original starter code preserved.
class CollectionTest : public ::testing::Test
{
protected:
  std::unique_ptr<std::vector<int>> collection;

  void SetUp() override
  {
    collection.reset(new std::vector<int>);
  }

  void TearDown() override
  {
    collection->clear();
    collection.reset(nullptr);
  }

  // Add count random integers in the range [0, 99].
  void add_entries(int count)
  {
    assert(count > 0);
    for (auto i = 0; i < count; ++i)
      collection->push_back(rand() % 100);
  }
};

// ASSERT_* stops the current test if its condition is false.
// EXPECT_* records a failure but allows the test to continue.

// Starter test 1: verify the collection is allocated.
TEST_F(CollectionTest, CollectionSmartPointerIsNotNull)
{
  ASSERT_TRUE(collection);
  ASSERT_NE(collection.get(), nullptr);
}

// Starter test 2: a new vector is empty.
TEST_F(CollectionTest, IsEmptyOnCreate)
{
  ASSERT_TRUE(collection->empty());
  ASSERT_EQ(collection->size(), 0U);
}

// Intentionally failing demonstration from the starter file.
// Disabled so it does not cause a failure in the final test run.
/*
TEST_F(CollectionTest, AlwaysFail)
{
  FAIL();
}
*/

// Required test 1: add one entry to an initially empty vector.
TEST_F(CollectionTest, CanAddToEmptyVector)
{
  ASSERT_TRUE(collection->empty());
  ASSERT_EQ(collection->size(), 0U);

  add_entries(1);

  EXPECT_FALSE(collection->empty());
  EXPECT_EQ(collection->size(), 1U);
}

// Required test 2: add five entries and verify the resulting size.
TEST_F(CollectionTest, CanAddFiveValuesToVector)
{
  ASSERT_TRUE(collection->empty());

  add_entries(5);

  EXPECT_FALSE(collection->empty());
  EXPECT_EQ(collection->size(), 5U);
}

// Required test 3: max_size() must be at least size() for several sizes.
TEST_F(CollectionTest, MaxSizeIsAtLeastSizeForZeroOneFiveAndTenEntries)
{
  for (int count : {0, 1, 5, 10})
  {
    collection->clear();
    if (count > 0)
      add_entries(count); // Avoid add_entries(0), which violates its precondition.

    ASSERT_EQ(collection->size(), static_cast<std::size_t>(count));
    EXPECT_GE(collection->max_size(), collection->size());
  }
}

// Required test 4: capacity() must be at least size() for several sizes.
TEST_F(CollectionTest, CapacityIsAtLeastSizeForZeroOneFiveAndTenEntries)
{
  for (int count : {0, 1, 5, 10})
  {
    collection->clear();
    if (count > 0)
      add_entries(count);

    ASSERT_EQ(collection->size(), static_cast<std::size_t>(count));
    EXPECT_GE(collection->capacity(), collection->size());
  }
}

// Required test 5: resize() can grow the vector, preserving prior entries.
TEST_F(CollectionTest, ResizeCanIncreaseCollectionSize)
{
  add_entries(5);
  const std::vector<int> originalEntries = *collection;

  collection->resize(10);

  ASSERT_EQ(collection->size(), 10U);
  EXPECT_TRUE(std::equal(originalEntries.begin(), originalEntries.end(),
                         collection->begin()));
  // New int elements are value-initialized to zero.
  EXPECT_TRUE(std::all_of(collection->begin() + 5, collection->end(),
                          [](int value) { return value == 0; }));
}

// Required test 6: resize() can shrink the vector and preserve its prefix.
TEST_F(CollectionTest, ResizeCanDecreaseCollectionSize)
{
  add_entries(10);
  const std::vector<int> firstFive(collection->begin(), collection->begin() + 5);

  collection->resize(5);

  ASSERT_EQ(collection->size(), 5U);
  EXPECT_TRUE(std::equal(firstFive.begin(), firstFive.end(),
                         collection->begin()));
}

// Required test 7: resizing to zero removes all elements.
TEST_F(CollectionTest, ResizeCanDecreaseCollectionSizeToZero)
{
  add_entries(5);
  ASSERT_EQ(collection->size(), 5U);

  collection->resize(0);

  EXPECT_EQ(collection->size(), 0U);
  EXPECT_TRUE(collection->empty());
}

// Required test 8: clear() removes every element from the vector.
TEST_F(CollectionTest, ClearRemovesAllEntries)
{
  add_entries(5);
  ASSERT_FALSE(collection->empty());

  collection->clear();

  EXPECT_TRUE(collection->empty());
  EXPECT_EQ(collection->size(), 0U);
}

// Required test 9: erase(begin(), end()) removes the entire range.
TEST_F(CollectionTest, EraseFullRangeRemovesAllEntries)
{
  add_entries(5);
  ASSERT_EQ(collection->size(), 5U);

  collection->erase(collection->begin(), collection->end());

  EXPECT_TRUE(collection->empty());
  EXPECT_EQ(collection->size(), 0U);
}

// Required test 10: reserve() increases capacity without adding entries.
TEST_F(CollectionTest, ReserveIncreasesCapacityWithoutChangingSize)
{
  add_entries(5);
  const std::vector<int> originalEntries = *collection;
  const std::size_t originalCapacity = collection->capacity();
  const std::size_t requestedCapacity = originalCapacity + 10U;

  collection->reserve(requestedCapacity);

  EXPECT_GE(collection->capacity(), requestedCapacity);
  EXPECT_GT(collection->capacity(), originalCapacity);
  EXPECT_EQ(collection->size(), 5U);
  EXPECT_EQ(*collection, originalEntries);
}

// Required test 11 (negative): at(0) on an empty vector is out of range.
TEST_F(CollectionTest, AtThrowsOutOfRangeForEmptyCollection)
{
  ASSERT_TRUE(collection->empty());

  EXPECT_THROW(collection->at(0), std::out_of_range);
  EXPECT_EQ(collection->size(), 0U);
}

// Original test 12 (positive): at() can update an existing entry.
TEST_F(CollectionTest, AtCanModifyAnExistingEntry)
{
  add_entries(3);
  ASSERT_EQ(collection->size(), 3U);

  collection->at(1) = 42;

  EXPECT_EQ(collection->at(1), 42);
  EXPECT_EQ(collection->size(), 3U);
}

// Original test 13 (negative): index == size() is outside valid bounds.
TEST_F(CollectionTest, AtThrowsOutOfRangeWhenIndexEqualsSize)
{
  add_entries(3);
  ASSERT_EQ(collection->size(), 3U);

  EXPECT_THROW(collection->at(collection->size()), std::out_of_range);
  EXPECT_EQ(collection->size(), 3U);
}
