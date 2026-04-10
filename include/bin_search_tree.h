#ifndef BIN_SEARCH_TREE_H
#define BIN_SEARCH_TREE_H

#ifdef __cplusplus
extern "C" {
#endif

typedef int Key;
typedef struct Node {
    Key key;
    struct Node *left, *right;
    int size;
} Node;

typedef Node* NodePtr;

NodePtr BSTCeiling(NodePtr root, Key key);
int BSTRank(NodePtr root, Key key);
NodePtr BSTSelect(NodePtr root, int k);
Key BSTMin(NodePtr root);
Key BSTMax(NodePtr root);
NodePtr BSTDeleteMax(NodePtr root);
void BSTPrintReverse(const NodePtr root);

NodePtr BSTInsert(NodePtr root, Key key);
void BSTFree(NodePtr root);

#ifdef __cplusplus
}
#endif

#endif