#ifndef LLRB_H
#define LLRB_H

#include "bin_search_tree.h" 
#include <stdbool.h>

#define RED true
#define BLACK false

#ifdef __cplusplus
extern "C" {
#endif


NodePtr llrb_put(NodePtr h, Key key, Value val);
bool isRed(const NodePtr x);
NodePtr rotateLeft(NodePtr h);
NodePtr rotateRight(NodePtr h);
void flipColors(NodePtr h);


bool test_LLRBProperties(NodePtr root);
void test_LLRBBalance(void);
int getTreeHeight(NodePtr x);

NodePtr BSTBuildMinimal(int arr[], int start, int end);

bool BSTIsBalanced(NodePtr root);

#ifdef __cplusplus
}
#endif

#endif