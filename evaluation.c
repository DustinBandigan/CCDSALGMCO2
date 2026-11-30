#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "bst.h"

#define REPEATS 3

// generates a random DNA string
char *generateDNA(int n) {
    char bases[] = "acgt";
    char *dna = malloc((size_t)n + 1);

    if (dna == NULL)
        return NULL;

    for (int i = 0; i < n; i++) {
        dna[i] = bases[rand() % 4];
    }

    dna[n] = '\0';
    return dna;
}

int main(void) {

    // required DNA lengths and k-mer sizes
    int sizes[] = {10000, 100000, 1000000};
    int kValues[] = {5, 6, 7};

    // CSV header for the results
    printf("n,k,average_time_seconds\n");

    // tests each DNA length
    for (int i = 0; i < 3; i++) {
        int n = sizes[i];

        // fixed seed so the same DNA can be generated again
        srand(12345 + n);

        char *dna = generateDNA(n);

        if (dna == NULL) {
            fprintf(stderr, "DNA allocation failed.\n");
            return 1;
        }

        // tests each k-mer size
        for (int j = 0; j < 3; j++) {
            int k = kValues[j];
            double totalTime = 0.0;

            // repeats each test three times
            for (int trial = 0; trial < REPEATS; trial++) {

                // creates an empty BST for each trial
                BSTNode *root = create();

                // starts measuring execution time
                clock_t start = clock();

                int success = 1;

                // extracts and inserts k-mers into the BST
                for (int p = 0; p <= n - k; p++) {
                    if (!insert(&root, dna + p, k)) {
                        success = 0;
                        break;
                    }
                }

                // stops measuring execution time
                clock_t end = clock();

                if (!success) {
                    fprintf(stderr, "BST insertion failed.\n");
                    destroy(root);
                    free(dna);
                    return 1;
                }

                // converts CPU clock ticks into seconds
                totalTime +=
                    (double)(end - start) / CLOCKS_PER_SEC;

                // frees memory after each trial
                destroy(root);
            }

            // prints the average execution time
            printf("%d,%d,%.6f\n",
                   n, k, totalTime / REPEATS);
        }

        // frees the generated DNA string
        free(dna);
    }

    return 0;
}
