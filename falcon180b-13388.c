//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_LENGTH 100
#define MAX_VALUE_LENGTH 1000
#define MAX_NUM_KEYS 100

typedef struct {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
} KeyValuePair;

int numKeys = 0;
KeyValuePair keys[MAX_NUM_KEYS];

void addKeyValuePair(char* key, char* value) {
    if (numKeys >= MAX_NUM_KEYS) {
        printf("Error: Maximum number of key-value pairs reached.\n");
        return;
    }

    int keyLen = strlen(key);
    if (keyLen > MAX_KEY_LENGTH) {
        printf("Error: Key is too long.\n");
        return;
    }

    int valueLen = strlen(value);
    if (valueLen > MAX_VALUE_LENGTH) {
        printf("Error: Value is too long.\n");
        return;
    }

    strcpy(keys[numKeys].key, key);
    strcpy(keys[numKeys].value, value);
    numKeys++;
}

void printKeyValuePairs() {
    for (int i = 0; i < numKeys; i++) {
        printf("%s: %s\n", keys[i].key, keys[i].value);
    }
}

void sortKeyValuePairs(int (*comparator)(const void*, const void*)) {
    qsort(keys, numKeys, sizeof(KeyValuePair), comparator);
}

int compareKeys(const void* a, const void* b) {
    return strcmp(((KeyValuePair*)a)->key, ((KeyValuePair*)b)->key);
}

int compareValues(const void* a, const void* b) {
    return strcmp(((KeyValuePair*)a)->value, ((KeyValuePair*)b)->value);
}

int main() {
    addKeyValuePair("Name", "John Doe");
    addKeyValuePair("Age", "30");
    addKeyValuePair("City", "New York");

    printKeyValuePairs();

    sortKeyValuePairs(compareKeys);
    printKeyValuePairs();

    sortKeyValuePairs(compareValues);
    printKeyValuePairs();

    return 0;
}