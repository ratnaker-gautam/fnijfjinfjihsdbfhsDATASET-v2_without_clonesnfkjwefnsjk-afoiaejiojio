//Gemma-7B DATASET v1.0 Category: Database Indexing System ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>

#define MAX 10

typedef struct Node {
    int data;
    struct Node* next;
} Node;

struct HashTable {
    Node** buckets;
    int size;
    int loadFactor;
    int (*compare)(int, int);
};

int compare(int a, int b) {
    return a - b;
}

int main() {
    struct HashTable* ht = malloc(sizeof(struct HashTable));
    ht->buckets = (Node**)malloc(MAX * sizeof(Node));
    ht->size = MAX;
    ht->loadFactor = 0;
    ht->compare = compare;

    Node* newNode = malloc(sizeof(Node));
    newNode->data = 10;
    newNode->next = NULL;

    insert(ht, newNode);

    newNode = malloc(sizeof(Node));
    newNode->data = 20;
    newNode->next = NULL;

    insert(ht, newNode);

    newNode = malloc(sizeof(Node));
    newNode->data = 30;
    newNode->next = NULL;

    insert(ht, newNode);

    search(ht, 20);

    free(ht);
    return 0;
}

void insert(struct HashTable* ht, Node* newNode) {
    int hash = ht->compare(newNode->data, 0);
    newNode->next = ht->buckets[hash];
    ht->buckets[hash] = newNode;
    ht->loadFactor++;
}

void search(struct HashTable* ht, int data) {
    int hash = ht->compare(data, 0);
    Node* current = ht->buckets[hash];
    while (current) {
        if (current->data == data) {
            printf("Node found!\n");
            return;
        }
        current = current->next;
    }
    printf("Node not found.\n");
}