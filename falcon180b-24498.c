//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_LENGTH 100
#define MAX_VALUE_LENGTH 1000
#define MAX_NUM_KEYS 100

typedef struct {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
} KeyValue;

typedef struct {
    KeyValue keyValues[MAX_NUM_KEYS];
    int numKeys;
} Index;

void createIndex(Index* index) {
    index->numKeys = 0;
}

void addKeyValue(Index* index, char* key, char* value) {
    if (index->numKeys >= MAX_NUM_KEYS) {
        printf("Error: Index is full.\n");
        return;
    }

    strncpy(index->keyValues[index->numKeys].key, key, MAX_KEY_LENGTH);
    strncpy(index->keyValues[index->numKeys].value, value, MAX_VALUE_LENGTH);

    index->numKeys++;
}

void printIndex(Index* index) {
    printf("Index:\n");
    for (int i = 0; i < index->numKeys; i++) {
        printf("Key: %s, Value: %s\n", index->keyValues[i].key, index->keyValues[i].value);
    }
}

void searchIndex(Index* index, char* key) {
    for (int i = 0; i < index->numKeys; i++) {
        if (strcmp(index->keyValues[i].key, key) == 0) {
            printf("Value: %s\n", index->keyValues[i].value);
            return;
        }
    }

    printf("Key not found.\n");
}

int main() {
    Index index;
    createIndex(&index);

    addKeyValue(&index, "apple", "red");
    addKeyValue(&index, "banana", "yellow");
    addKeyValue(&index, "cherry", "red");

    printIndex(&index);

    searchIndex(&index, "apple");
    searchIndex(&index, "orange");

    return 0;
}