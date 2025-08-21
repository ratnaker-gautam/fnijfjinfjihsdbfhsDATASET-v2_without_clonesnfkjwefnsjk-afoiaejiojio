//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: paranoid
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
    keyValuePairs = (KeyValuePair *)malloc(MAX_NUM_KEYS * sizeof(KeyValuePair));
    if (keyValuePairs == NULL) {
        printf("Error: could not allocate memory for key-value pairs.\n");
        exit(1);
    }
    memset(keyValuePairs, 0, MAX_NUM_KEYS * sizeof(KeyValuePair));
}

void addKeyValuePair(char *key, char *value) {
    if (numKeys >= MAX_NUM_KEYS) {
        printf("Error: maximum number of key-value pairs reached.\n");
        exit(1);
    }
    strncpy(keyValuePairs[numKeys].key, key, MAX_KEY_LENGTH - 1);
    strncpy(keyValuePairs[numKeys].value, value, MAX_VALUE_LENGTH - 1);
    numKeys++;
}

void printKeyValuePairs() {
    for (int i = 0; i < numKeys; i++) {
        printf("%s -> %s\n", keyValuePairs[i].key, keyValuePairs[i].value);
    }
}

void destroy() {
    free(keyValuePairs);
}

int main() {
    init();
    addKeyValuePair("apple", "red");
    addKeyValuePair("banana", "yellow");
    addKeyValuePair("cherry", "red");
    printKeyValuePairs();
    destroy();
    return 0;
}