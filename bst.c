#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "bst.h"

BSTNode *create(void) {         //creates an empty
    return NULL;
}
//this basically searches for a substring, returns NULL if none
BSTNode *search(BSTNode *root, const char *key, int k) {
    while (root != NULL) {
        int cmp = strncmp(key, root->kmer, k);

        if (cmp == 0)
            return root;

        root = (cmp < 0) ? root->left : root->right;
    }
    return NULL;
}
// this insterts a new DNA substring, if it exist already it will increase freq.
int insert(BSTNode **root, const char *key, int k) {
    while (*root != NULL) {
        int cmp = strncmp(key, (*root)->kmer, k);

        if (cmp == 0) {
            (*root)->frequency++;
            return 1;
        }

        root = (cmp < 0)
            ? &(*root)->left
            : &(*root)->right;
    }

    BSTNode *node = malloc(sizeof(BSTNode));
    if (node == NULL)
        return 0;

    node->kmer = malloc(k + 1);
    if (node->kmer == NULL) {
        free(node);
        return 0;
    }

    memcpy(node->kmer, key, k);
    node->kmer[k] = '\0';
    node->frequency = 1;
    node->left = NULL;
    node->right = NULL;

    *root = node;
    return 1;
}

void display(BSTNode *root) { //displays all DNA substring and thier freq.
    if (root == NULL)
        return;

    display(root->left);
    printf("%s: %d\n", root->kmer, root->frequency);
    display(root->right);
}

void destroy(BSTNode *root) { //frees memory allocated to each BST
    if (root == NULL)
        return;

    destroy(root->left);
    destroy(root->right);

    free(root->kmer);
    free(root);
}
