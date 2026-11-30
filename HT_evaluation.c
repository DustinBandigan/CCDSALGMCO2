#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// HASH_1.c has its own main(), so we rename it here to avoid a clash
#define main ht_main_unused
#include "HASH_1.c"
#undef main

#define REPEATS 30

// generates a random DNA string (same method as evaluation.c)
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

// builds the hash table REPEATS times and returns the average time in seconds
// (building = creating the table + inserting every k-mer; freeing is not timed)
double timeHT(const char *dna, int k, HashFn hf) {
    double totalTime = 0.0;

    for (int trial = 0; trial < REPEATS; trial++) {
        clock_t start = clock();

        HashTable *ht = computeKmerHT(dna, k, hf);

        clock_t end = clock();

        totalTime += (double)(end - start) / CLOCKS_PER_SEC;

        freeTable(ht);
    }

    return totalTime / REPEATS;
}

// counts distinct k-mers and collisions in a finished table
// collision = a new distinct k-mer placed in a slot that already had another k-mer
// so collisions = distinct k-mers - number of non-empty slots
void countCollisions(HashTable *ht, int *distinct, int *collisions) {
    int total = 0;
    int usedSlots = 0;

    for (int i = 0; i < ht->size; i++) {
        int chainLength = 0;
        Node *cur = ht->slots[i];

        while (cur != NULL) {
            chainLength++;
            cur = cur->next;
        }

        total += chainLength;
        if (chainLength > 0)
            usedSlots++;
    }

    *distinct = total;
    *collisions = total - usedSlots;
}

int main(void) {

    // required DNA lengths and k-mer sizes
    int sizes[] = {10000, 100000, 1000000};
    int kValues[] = {5, 6, 7};

    FILE *timeFile = fopen("ht_results.csv", "w");
    FILE *collFile = fopen("ht_collisions.csv", "w");

    if (timeFile == NULL || collFile == NULL) {
        fprintf(stderr, "Could not create the output files.\n");
        return 1;
    }

    // CSV headers
    fprintf(timeFile, "n,k,hash1_average_time_seconds,hash2_average_time_seconds\n");
    fprintf(collFile, "n,k,distinct_kmers,collisions_hash1,collisions_hash2\n");

    // tests each DNA length
    for (int i = 0; i < 3; i++) {
        int n = sizes[i];

        // same seed as evaluation.c so both use the same DNA
        srand(12345 + n);

        char *dna = generateDNA(n);

        if (dna == NULL) {
            fprintf(stderr, "DNA allocation failed.\n");
            return 1;
        }

        // tests each k-mer size
        for (int j = 0; j < 3; j++) {
            int k = kValues[j];

            // running time of both hash functions
            double t1 = timeHT(dna, k, hash);
            double t2 = timeHT(dna, k, hash2);
            fprintf(timeFile, "%d,%d,%.6f,%.6f\n", n, k, t1, t2);

            // collisions of both hash functions
            HashTable *h1 = computeKmerHT(dna, k, hash);
            HashTable *h2 = computeKmerHT(dna, k, hash2);
            int d1, c1, d2, c2;
            countCollisions(h1, &d1, &c1);
            countCollisions(h2, &d2, &c2);
            fprintf(collFile, "%d,%d,%d,%d,%d\n", n, k, d1, c1, c2);

            if (d1 != d2)
                fprintf(stderr, "Warning: distinct k-mer counts differ.\n");

            freeTable(h1);
            freeTable(h2);
        }

        // frees the generated DNA string
        free(dna);
    }

    fclose(timeFile);
    fclose(collFile);

    printf("Done. Created ht_results.csv and ht_collisions.csv\n");
    return 0;
}
