#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef int (*HashFn)(const char *, int, int);

typedef struct node {
    char *kmer;          // malloc'd copy of the k-mer
    int count;
    struct node *next;   // chaining
} Node;

typedef struct {
    Node **slots;        // array of n head pointers
    int size;
    HashFn hf;           
} HashTable;

int charCode(char c) {
    switch (c) {
        case 'a': return 0;
        case 'c': return 1;
        case 'g': return 2;
        default:  return 3;  // 't'
    }
}

int hash(const char *s, int k, int size) {
    long h = 0;
    for (int i = 0; i < k; i++)
        h = (h * 4 + charCode(s[i])) % size;
    return (int)h;
}

int hash2(const char *s, int k, int size) {
    unsigned long h = 5381;
    for (int i = 0; i < k; i++)
        h = h * 33 + s[i];
    return (int)(h % size);
}


HashTable *initTable(int n, HashFn hf) {
    HashTable *ht = malloc(sizeof(HashTable));
    ht->size = n;
    ht->hf = hf;                            // new
    ht->slots = calloc(n, sizeof(Node *));
    return ht;
}

void insert(HashTable *ht, const char *s, int k) {
    int idx = ht->hf(s, k, ht->size);

    // 1. look through the chain for this k-mer
    Node *cur = ht->slots[idx];
    while (cur != NULL) {
        if (strncmp(cur->kmer, s, k) == 0) {
            cur->count++;      // already seen it, just bump the count
            return;
        }
        cur = cur->next;
    }

    // 2. not found, so make a new node
    Node *newNode = malloc(sizeof(Node));
    newNode->kmer = malloc(k + 1);
    strncpy(newNode->kmer, s, k);
    newNode->kmer[k] = '\0';   // s isn't terminated at k, so we do it ourselves
    newNode->count = 1;

    // 3. stick it at the front of the chain
    newNode->next = ht->slots[idx];
    ht->slots[idx] = newNode;
}

void printTable(HashTable *ht) {
    for (int i = 0; i < ht->size; i++) {
        Node *cur = ht->slots[i];
        while (cur != NULL) {
            printf("%s: %d\n", cur->kmer, cur->count);
            cur = cur->next;
        }
    }
}


HashTable *computeKmerHT(const char *dna, int k, HashFn hf) {
    int n = strlen(dna);
    HashTable *ht = initTable(n, hf);

    for (int i = 0; i <= n - k; i++)
        insert(ht, &dna[i], k);

    return ht;
}

void freeTable(HashTable *ht) {
    for (int i = 0; i < ht->size; i++) {
        Node *cur = ht->slots[i];
        while (cur != NULL) {
            Node *temp = cur->next;   // save next BEFORE freeing cur
            free(cur->kmer);
            free(cur);
            cur = temp;
        }
    }
    free(ht->slots);
    free(ht);
}

int main() {
    char dna[] = "taccaccaccatag";
    int k = 6;

    HashTable *ht1 = computeKmerHT(dna, k, hash);
    printf("Hash 1 (base-4):\n");
    printTable(ht1);
    freeTable(ht1);

    HashTable *ht2 = computeKmerHT(dna, k, hash2);
    printf("\nHash 2 (djb2):\n");
    printTable(ht2);
    freeTable(ht2);

    return 0;
}

