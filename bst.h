#ifndef BST_H
#define BST_H

typedef struct BSTNode {
    char *kmer;     //this stores the DNA substring
    int frequency;      //this counts it
    struct BSTNode *left;       //points at the left child
    struct BSTNode *right;      // points at the right child
} BSTNode; 

// this declares the functions used on the BST operations
BSTNode *create(void);
BSTNode *search(BSTNode *root, const char *key, int k);
int insert(BSTNode **root, const char *key, int k);
void display(BSTNode *root);
void destroy(BSTNode *root);

#endif
