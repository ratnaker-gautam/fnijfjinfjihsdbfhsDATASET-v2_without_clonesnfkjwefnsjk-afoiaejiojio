//Falcon-180B DATASET v1.0 Category: Searching algorithm ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ELEMENTS 1000
#define MAX_STRING_LENGTH 100

typedef struct {
    char *key;
    int value;
} HashTableElement;

HashTableElement hashTable[MAX_ELEMENTS];
int numElements = 0;

void initHashTable() {
    for (int i = 0; i < MAX_ELEMENTS; i++) {
        hashTable[i].key = NULL;
        hashTable[i].value = -1;
    }
    numElements = 0;
}

int hash(char *key) {
    int hashValue = 0;
    for (int i = 0; i < strlen(key); i++) {
        hashValue += key[i];
    }
    return hashValue % MAX_ELEMENTS;
}

void insert(char *key, int value) {
    int index = hash(key);
    while (hashTable[index].key!= NULL && strcmp(hashTable[index].key, key)!= 0) {
        index = (index + 1) % MAX_ELEMENTS;
    }
    if (hashTable[index].key == NULL) {
        numElements++;
    }
    hashTable[index].key = strdup(key);
    hashTable[index].value = value;
}

int search(char *key) {
    int index = hash(key);
    while (hashTable[index].key!= NULL && strcmp(hashTable[index].key, key)!= 0) {
        index = (index + 1) % MAX_ELEMENTS;
    }
    if (hashTable[index].key == NULL) {
        return -1;
    }
    return hashTable[index].value;
}

void delete(char *key) {
    int index = hash(key);
    while (hashTable[index].key!= NULL && strcmp(hashTable[index].key, key)!= 0) {
        index = (index + 1) % MAX_ELEMENTS;
    }
    if (hashTable[index].key == NULL) {
        return;
    }
    free(hashTable[index].key);
    hashTable[index].key = NULL;
    numElements--;
}

void printHashTable() {
    for (int i = 0; i < MAX_ELEMENTS; i++) {
        if (hashTable[i].key!= NULL) {
            printf("%s -> %d\n", hashTable[i].key, hashTable[i].value);
        }
    }
}

int main() {
    initHashTable();
    insert("apple", 1);
    insert("banana", 2);
    insert("cherry", 3);
    printHashTable();
    int value = search("banana");
    printf("Value of banana: %d\n", value);
    delete("banana");
    printHashTable();
    return 0;
}