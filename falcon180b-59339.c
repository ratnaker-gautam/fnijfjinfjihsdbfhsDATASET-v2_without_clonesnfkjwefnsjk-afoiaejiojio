//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_SIZE 100
#define MAX_VALUE_SIZE 1000
#define MAX_NUM_KEYS 1000

typedef struct {
    char key[MAX_KEY_SIZE];
    char value[MAX_VALUE_SIZE];
} KeyValuePair;

int numKeys = 0;
KeyValuePair keyValuePairs[MAX_NUM_KEYS];

void insertKeyValuePair(char* key, char* value) {
    if(numKeys >= MAX_NUM_KEYS) {
        printf("Error: Maximum number of key-value pairs reached.\n");
        return;
    }

    strcpy(keyValuePairs[numKeys].key, key);
    strcpy(keyValuePairs[numKeys].value, value);
    numKeys++;
}

void deleteKeyValuePair(char* key) {
    int i;

    for(i = 0; i < numKeys; i++) {
        if(strcmp(keyValuePairs[i].key, key) == 0) {
            memmove(&keyValuePairs[i], &keyValuePairs[i+1], sizeof(KeyValuePair) * (numKeys - i - 1));
            numKeys--;
            break;
        }
    }
}

void updateKeyValuePair(char* key, char* value) {
    int i;

    for(i = 0; i < numKeys; i++) {
        if(strcmp(keyValuePairs[i].key, key) == 0) {
            strcpy(keyValuePairs[i].value, value);
            break;
        }
    }
}

void searchKeyValuePair(char* key, char* value) {
    int i;

    for(i = 0; i < numKeys; i++) {
        if(strcmp(keyValuePairs[i].key, key) == 0) {
            printf("Key: %s\nValue: %s\n", keyValuePairs[i].key, keyValuePairs[i].value);
            break;
        }
    }
}

void printAllKeyValuePairs() {
    int i;

    for(i = 0; i < numKeys; i++) {
        printf("Key: %s\nValue: %s\n", keyValuePairs[i].key, keyValuePairs[i].value);
    }
}

int main() {
    insertKeyValuePair("Name", "John");
    insertKeyValuePair("Age", "25");

    searchKeyValuePair("Name", "John");

    updateKeyValuePair("Age", "26");

    printAllKeyValuePairs();

    deleteKeyValuePair("Name");

    printAllKeyValuePairs();

    return 0;
}