//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_LENGTH 100
#define MAX_VALUE_LENGTH 1000
#define MAX_NUM_KEYS 1000

typedef struct {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
} KeyValue;

int numKeys = 0;
KeyValue keys[MAX_NUM_KEYS];

void addKey(char* key, char* value) {
    if (numKeys >= MAX_NUM_KEYS) {
        printf("Error: Too many keys\n");
        return;
    }

    strncpy(keys[numKeys].key, key, MAX_KEY_LENGTH);
    strncpy(keys[numKeys].value, value, MAX_VALUE_LENGTH);

    numKeys++;
}

void searchKey(char* key) {
    int i;
    for (i = 0; i < numKeys; i++) {
        if (strcmp(keys[i].key, key) == 0) {
            printf("%s: %s\n", key, keys[i].value);
            return;
        }
    }

    printf("Key not found\n");
}

int main() {
    addKey("apple", "red");
    addKey("banana", "yellow");
    addKey("cherry", "red");

    searchKey("apple");
    searchKey("banana");
    searchKey("cherry");
    searchKey("orange");

    return 0;
}