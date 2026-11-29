#include <stdio.h>
#include <string.h>
#include "bst.h"

int main(void) {
    const char *dna = "atcgatc"; //sample DNA string and substring lenght
    int k = 3;
    int n = strlen(dna);

    BSTNode *root = create(); //creates an empty BST

    if (k <= 0 || k > n) { //will check if k value is valid 
        printf("Invalid k value.\n");
        return 1;
    }

    for (int i = 0; i <= n - k; i++) { //extracts each k-mer and insterts it on the BST
        if (!insert(&root, dna + i, k)) {
            printf("Memory allocation failed.\n");
            destroy(root);
            return 1;
        }
    }

    printf("K-mer distribution:\n"); //displays the freq. of each substring
    display(root);

    destroy(root); //frees the memory used by the BST
    root = NULL;

    return 0;
}
