//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_LENGTH 100
#define MAX_VALUE_LENGTH 1000
#define MAX_NUM_KEYS 1000

typedef struct {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
} KeyValuePair;

int numKeys = 0;
KeyValuePair *keyValuePairs = NULL;

void init() {
    keyValuePairs = malloc(MAX_NUM_KEYS * sizeof(KeyValuePair));
    if (keyValuePairs == NULL) {
        printf("Error: Could not allocate memory for key-value pairs.\n");
        exit(1);
    }
    numKeys = 0;
}

void addKeyValuePair(char *key, char *value) {
    if (numKeys >= MAX_NUM_KEYS) {
        printf("Error: Maximum number of key-value pairs reached.\n");
        exit(1);
    }
    strncpy(keyValuePairs[numKeys].key, key, MAX_KEY_LENGTH);
    strncpy(keyValuePairs[numKeys].value, value, MAX_VALUE_LENGTH);
    numKeys++;
}

void printKeyValuePairs() {
    for (int i = 0; i < numKeys; i++) {
        printf("Key: %s, Value: %s\n", keyValuePairs[i].key, keyValuePairs[i].value);
    }
}

int main() {
    init();

    addKeyValuePair("Name", "John");
    addKeyValuePair("Age", "30");
    addKeyValuePair("City", "New York");

    printKeyValuePairs();

    return 0;
}