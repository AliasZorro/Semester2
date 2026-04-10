#ifndef BIN_SEARCH_TREE_H
#define BIN_SEARCH_TREE_H

#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef int Key;
typedef void *Value;

typedef struct Node {
    Key key;
    Value val;
    struct Node *left;
    struct Node *right;
    int size;   
    bool color; 
} Node;

typedef Node* NodePtr;


NodePtr bst_put(NodePtr root, Key key, Value val); 
NodePtr BSTCeiling(NodePtr root, Key key);
int BSTRank(NodePtr root, Key key);
NodePtr BSTSelect(NodePtr root, int k);
Key BSTMin(NodePtr root);
Key BSTMax(NodePtr root);
NodePtr BSTDeleteMax(NodePtr root);
void BSTPrintReverse(const NodePtr root);
void BSTFree(NodePtr root);

#ifdef __cplusplus
}
#endif

#endif