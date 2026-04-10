#include "llrb.h"
#include "bin_search_tree.h"
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>


static int getSize(NodePtr x) { 
    return (x == NULL) ? 0 : x->size; 
}

static void updateSize(NodePtr x) {
    if (x != NULL) x->size = 1 + getSize(x->left) + getSize(x->right);
}

bool isRed(const NodePtr x) {
    if (x == NULL) return false;
    return x->color == RED;
}

NodePtr rotateLeft(NodePtr h) {
    assert(h != NULL && isRed(h->right));
    NodePtr x = h->right;
    h->right = x->left;
    x->left = h;
    x->color = h->color;
    h->color = RED;
    
    x->size = h->size; 
    updateSize(h);
    return x;
}

NodePtr rotateRight(NodePtr h) {
    assert(h != NULL && isRed(h->left));
    NodePtr x = h->left;
    h->left = x->right;
    x->right = h;
    x->color = h->color;
    h->color = RED;
    
    x->size = h->size;
    updateSize(h);
    return x;
}

void flipColors(NodePtr h) {
    h->color = !h->color;
    if (h->left) h->left->color = !h->left->color;
    if (h->right) h->right->color = !h->right->color;
}



NodePtr llrb_put(NodePtr h, Key key, Value val) {
    if (h == NULL) {
        NodePtr x = (NodePtr)malloc(sizeof(Node));
        if (!x) return NULL;
        x->key = key; x->val = val;
        x->left = x->right = NULL;
        x->color = RED; x->size = 1;
        return x;
    }

    if (key < h->key)      h->left = llrb_put(h->left, key, val);
    else if (key > h->key) h->right = llrb_put(h->right, key, val);
    else h->val = val;

    
    if (isRed(h->right) && !isRed(h->left))      h = rotateLeft(h);
    if (isRed(h->left) && isRed(h->left->left)) h = rotateRight(h);
    if (isRed(h->left) && isRed(h->right))      flipColors(h);

    updateSize(h);
    return h;
}


static bool validateNodeProperties(NodePtr x) {
    if (x == NULL) return true;
    
    // 1. No right-leaning red links
    if (isRed(x->right)) return false; 

    // 2. No two red links in a row (left-left)
    if (isRed(x) && isRed(x->left)) return false; 

    return validateNodeProperties(x->left) && validateNodeProperties(x->right);
}

bool test_LLRBProperties(NodePtr root) {
    if (root == NULL) return true;
    // 3. Root must be BLACK
    if (isRed(root)) return false;
    return validateNodeProperties(root);
}


int getTreeHeight(NodePtr x) {
    if (x == NULL) return -1;
    int lh = getTreeHeight(x->left);
    int rh = getTreeHeight(x->right);
    return (lh > rh ? lh : rh) + 1;
}

void test_LLRBBalance() {
    NodePtr bstRoot = NULL;
    NodePtr llrbRoot = NULL;
    int n = 100;

    for (int i = 0; i < n; i++) {
        bstRoot = bst_put(bstRoot, i, NULL); 
        llrbRoot = llrb_put(llrbRoot, i, NULL); 
    }

    printf("BST Height (Expected ~%d): %d\n", n-1, getTreeHeight(bstRoot));
    printf("LLRB Height (Expected ~%f): %d\n", 2.0 * (0.693 * (6.64)), getTreeHeight(llrbRoot));

    BSTFree(bstRoot);
    BSTFree(llrbRoot);
}



static NodePtr createNodeForMinimal(Key key) {
    NodePtr x = (NodePtr)malloc(sizeof(Node));
    if (x == NULL) return NULL;
    x->key = key;
    x->val = NULL;
    x->left = x->right = NULL;
    x->size = 1;
    x->color = BLACK; // Standard BST nodes are usually black
    return x;
}


NodePtr BSTBuildMinimal(int arr[], int start, int end) {
    if (start > end) return NULL;

    int mid = start + (end - start) / 2;

    NodePtr x = createNodeForMinimal(arr[mid]);


    x->left = BSTBuildMinimal(arr, start, mid - 1);
    x->right = BSTBuildMinimal(arr, mid + 1, end);


    x->size = 1 + (x->left ? x->left->size : 0) + (x->right ? x->right->size : 0);

    return x;
}



static int checkHeight(NodePtr x) {
    if (x == NULL) return 0;

    //left
    int leftHeight = checkHeight(x->left);
    if (leftHeight == -1) return -1; 

    //right
    int rightHeight = checkHeight(x->right);
    if (rightHeight == -1) return -1; 

    //current node balance
    int diff = leftHeight - rightHeight;
    if (diff < 0) diff = -diff; 

    if (diff > 1) {
        return -1; 
    }

    
    return (leftHeight > rightHeight ? leftHeight : rightHeight) + 1;
}


bool BSTIsBalanced(NodePtr root) {
    return checkHeight(root) != -1;
}