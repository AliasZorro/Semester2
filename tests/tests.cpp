#include <gtest/gtest.h>
#include "bin_search_tree.h"


class BSTTest : public ::testing::Test {
protected:
    NodePtr root = nullptr;

    void SetUp() override {
        root = BSTInsert(root, 10);
        root = BSTInsert(root, 5);
        root = BSTInsert(root, 15);
        root = BSTInsert(root, 2);
        root = BSTInsert(root, 7);
    }

    void TearDown() override {
        BSTFree(root);
    }
};

TEST_F(BSTTest, MinMaxTests) {
    EXPECT_EQ(BSTMin(root), 2);
    EXPECT_EQ(BSTMax(root), 15);
}

TEST_F(BSTTest, CeilingTests) {
    EXPECT_EQ(BSTCeiling(root, 6)->key, 7);
    EXPECT_EQ(BSTCeiling(root, 11)->key, 15);
    EXPECT_EQ(BSTCeiling(root, 2)->key, 2);
    EXPECT_EQ(BSTCeiling(root, 20), nullptr);
}

TEST_F(BSTTest, RankTests) {
    EXPECT_EQ(BSTRank(root, 10), 3); // 2, 5, 7 are < 10
    EXPECT_EQ(BSTRank(root, 2), 0);
    EXPECT_EQ(BSTRank(root, 20), 5);
}

TEST_F(BSTTest, SelectTests) {
    EXPECT_EQ(BSTSelect(root, 0)->key, 2);
    EXPECT_EQ(BSTSelect(root, 2)->key, 7);
    EXPECT_EQ(BSTSelect(root, 4)->key, 15);
}

TEST_F(BSTTest, DeleteMaxTest) {
    root = BSTDeleteMax(root);
    EXPECT_EQ(BSTMax(root), 10);
    EXPECT_EQ(BSTRank(root, 10), 3); // Size should update correctly
}