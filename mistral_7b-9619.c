//MISTRAL-7B DATASET v1.0 Category: Searching algorithm ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define TABLE_SIZE 100000

typedef struct Element {
    int key;
    struct Element *next;
} Element;

Element *hashTable[TABLE_SIZE];

unsigned int myHashFunction(int key) {
    unsigned int hash = 0;
    for (int i = 0; key != 0; i++) {
        hash = (hash << 1) + hash + key % 101;
        key /= 101;
    }
    return hash % TABLE_SIZE;
}

void createHashTable() {
    for (int i = 0; i < TABLE_SIZE; i++) {
        hashTable[i] = NULL;
    }
}

Element *createNewElement(int key) {
    Element *newElement = (Element *)malloc(sizeof(Element));
    newElement->key = key;
    newElement->next = NULL;
    return newElement;
}

void insertIntoHashTable(int key) {
    unsigned int index = myHashFunction(key);
    Element *newElement = createNewElement(key);

    if (hashTable[index] == NULL) {
        hashTable[index] = newElement;
    } else {
        Element *current = hashTable[index];
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = newElement;
    }
}

int searchInHashTable(int key) {
    unsigned int index = myHashFunction(key);
    Element *current = hashTable[index];

    while (current != NULL) {
        if (current->key == key) {
            return 1;
        }
        current = current->next;
    }

    return 0;
}

int main() {
    srand(time(NULL));
    createHashTable();

    for (int i = 0; i < 100000; i++) {
        int randomKey = rand() % 1000000;
        insertIntoHashTable(randomKey);
    }

    int targetKey = rand() % 1000000;
    int result = searchInHashTable(targetKey);

    if (result) {
        printf("IntellectSearches: Found %d in the hash table!\n", targetKey);
    } else {
        printf("IntellectSearches: %d not found in the hash table.\n", targetKey);
    }

    return 0;
}