//Gemma-7B DATASET v1.0 Category: Database Indexing System ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

#define MAX_INDEX_SIZE 1024

typedef struct Node {
    char key[MAX_INDEX_SIZE];
    struct Node* next;
} Node;

typedef struct Index {
    Node** buckets;
    int size;
    int capacity;
} Index;

Index* createIndex(int capacity) {
    Index* index = malloc(sizeof(Index));
    index->buckets = malloc(sizeof(Node*) * capacity);
    index->size = 0;
    index->capacity = capacity;
    return index;
}

void insertIndex(Index* index, char key) {
    int bucketIndex = key % index->capacity;
    Node* newNode = malloc(sizeof(Node));
    strcpy(newNode->key, key);
    newNode->next = NULL;

    if (index->buckets[bucketIndex] == NULL) {
        index->buckets[bucketIndex] = newNode;
    } else {
        Node* temp = index->buckets[bucketIndex];
        while (temp->next) {
            temp = temp->next;
        }
        temp->next = newNode;
    }

    index->size++;
}

void searchIndex(Index* index, char key) {
    int bucketIndex = key % index->capacity;
    Node* current = index->buckets[bucketIndex];

    while (current) {
        if (strcmp(current->key, key) == 0) {
            printf("Key found: %s\n", key);
            return;
        }
        current = current->next;
    }

    printf("Key not found: %s\n", key);
}

int main() {
    Index* index = createIndex(10);
    insertIndex(index, "a");
    insertIndex(index, "b");
    insertIndex(index, "c");
    insertIndex(index, "d");
    insertIndex(index, "e");
    searchIndex(index, "a");
    searchIndex(index, "f");

    return 0;
}