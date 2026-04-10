#include "bin_search_tree.h"
#include <stdio.h>
#include <stdlib.h>

static int getSize(NodePtr x) { 
    return (x == NULL) ? 0 : x->size; 
}

static void updateSize(NodePtr x) {
    if (x != NULL) {
        x->size = 1 + getSize(x->left) + getSize(x->right);
    }
}

NodePtr bst_put(NodePtr x, Key key, Value val) {
    if (x == NULL) {
        NodePtr newNode = (NodePtr)malloc(sizeof(Node));
        if (!newNode) return NULL;
        newNode->key = key;
        newNode->val = val;
        newNode->left = newNode->right = NULL;
        newNode->size = 1;
        return newNode;
    }
    if (key < x->key) x->left = bst_put(x->left, key, val);
    else if (key > x->key) x->right = bst_put(x->right, key, val);
    else x->val = val; 
    
    updateSize(x);
    return x;
}

Key BSTMin(NodePtr x) {
    if (x->left == NULL) return x->key;
    return BSTMin(x->left);
}

Key BSTMax(NodePtr x) {
    if (x->right == NULL) return x->key;
    return BSTMax(x->right);
}

NodePtr BSTDeleteMax(NodePtr x) {
    if (x == NULL) return NULL;
    if (x->right == NULL) {
        NodePtr temp = x->left;
        free(x);
        return temp;
    }
    x->right = BSTDeleteMax(x->right);
    updateSize(x);
    return x;
}

NodePtr BSTCeiling(NodePtr x, Key key) {
    if (x == NULL) return NULL;
    if (key == x->key) return x;
    if (key > x->key) return BSTCeiling(x->right, key);
    
    NodePtr t = BSTCeiling(x->left, key);
    return (t != NULL) ? t : x;
}

int BSTRank(NodePtr x, Key key) {
    if (x == NULL) return 0;
    if (key < x->key) return BSTRank(x->left, key);
    if (key > x->key) return 1 + getSize(x->left) + BSTRank(x->right, key);
    return getSize(x->left);
}

NodePtr BSTSelect(NodePtr x, int k) {
    if (x == NULL) return NULL;
    int t = getSize(x->left);
    if (t > k) return BSTSelect(x->left, k);
    if (t < k) return BSTSelect(x->right, k - t - 1);
    return x;
}

void BSTPrintReverse(const NodePtr x) {
    if (x == NULL) return;
    BSTPrintReverse(x->right);
    printf("%d ", x->key);
    BSTPrintReverse(x->left);
}

void BSTFree(NodePtr x) {
    if (x == NULL) return;
    BSTFree(x->left);
    BSTFree(x->right);
    free(x);
}