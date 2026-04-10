#include <gtest/gtest.h>
#include "llrb.h"
#include <cstdio> // For sprintf if still needed, though not for Key

class LLRBTest : public ::testing::Test {
protected:
    NodePtr root = nullptr;

    void SetUp() override {
        root = nullptr;
    }

    void TearDown() override {
        BSTFree(root); // Ensure memory is cleaned up after each test
    }

    // Helper to insert and re-assign root
    // Note: Use (void*)(uintptr_t) for safer integer-to-pointer casting
    void Insert(Key key, int val) {
        root = llrb_put(root, key, (Value)(uintptr_t)val);
        if (root != nullptr) {
            root->color = BLACK; // The root must always be BLACK
        }
    }
};

// 1. Test LLRB Properties
TEST_F(LLRBTest, VerifyProperties) {
    Insert(50, 1); // Removed quotes, key is int
    Insert(25, 2);
    Insert(75, 3);
    
    // Check if the tree satisfies LLRB properties
    EXPECT_TRUE(test_LLRBProperties(root));
}

// 2. Test Balance with Ascending Input
TEST_F(LLRBTest, VerifyBalanceSortedInput) {
    int n = 100;
    for (int i = 0; i < n; i++) {
        // No buffer needed because Key is int
        Insert(i, i);
    }

    int height = getTreeHeight(root);
    
    // Height check: log2(100) is ~7. 2*log2(N) is the theoretical max for LLRB.
    EXPECT_LT(height, 14);
    EXPECT_TRUE(test_LLRBProperties(root));
}

// 3. Test Edge Case: Single Node
TEST_F(LLRBTest, SingleNodeProperty) {
    Insert(10, 1);
    EXPECT_FALSE(isRed(root)); // Root must be black
    EXPECT_TRUE(test_LLRBProperties(root));
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}