//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: dynamic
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

int main() {
    int numKeys = 0;
    KeyValuePair *keyValuePairs = NULL;

    // Initialize key-value pairs
    keyValuePairs = (KeyValuePair*)malloc(sizeof(KeyValuePair) * MAX_NUM_KEYS);
    if (keyValuePairs == NULL) {
        printf("Error: Failed to allocate memory for key-value pairs.\n");
        return 1;
    }
    memset(keyValuePairs, 0, sizeof(KeyValuePair) * MAX_NUM_KEYS);

    // Add key-value pairs
    strcpy(keyValuePairs[numKeys].key, "Name");
    strcpy(keyValuePairs[numKeys].value, "John");
    numKeys++;

    strcpy(keyValuePairs[numKeys].key, "Age");
    strcpy(keyValuePairs[numKeys].value, "30");
    numKeys++;

    // Sort key-value pairs by key
    for (int i = 0; i < numKeys - 1; i++) {
        for (int j = i + 1; j < numKeys; j++) {
            if (strcmp(keyValuePairs[i].key, keyValuePairs[j].key) > 0) {
                KeyValuePair temp = keyValuePairs[i];
                keyValuePairs[i] = keyValuePairs[j];
                keyValuePairs[j] = temp;
            }
        }
    }

    // Print key-value pairs
    for (int i = 0; i < numKeys; i++) {
        printf("Key: %s, Value: %s\n", keyValuePairs[i].key, keyValuePairs[i].value);
    }

    // Free memory
    free(keyValuePairs);
    return 0;
}