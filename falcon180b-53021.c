//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: creative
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
KeyValuePair keys[MAX_NUM_KEYS];

void init() {
    numKeys = 0;
}

int addKey(char* key, char* value) {
    if (numKeys >= MAX_NUM_KEYS) {
        printf("Error: Too many keys\n");
        return -1;
    }

    strncpy(keys[numKeys].key, key, MAX_KEY_LENGTH);
    strncpy(keys[numKeys].value, value, MAX_VALUE_LENGTH);

    numKeys++;

    return 0;
}

int searchKey(char* key) {
    int i;

    for (i = 0; i < numKeys; i++) {
        if (strcmp(keys[i].key, key) == 0) {
            printf("%s = %s\n", key, keys[i].value);
            return 0;
        }
    }

    printf("Key not found\n");
    return -1;
}

int main() {
    init();

    addKey("name", "John Doe");
    addKey("age", "30");
    addKey("city", "New York");

    searchKey("name");
    searchKey("address");

    return 0;
}