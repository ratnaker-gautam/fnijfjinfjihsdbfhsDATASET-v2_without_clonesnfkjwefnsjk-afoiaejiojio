//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_LENGTH 50
#define MAX_VALUE_LENGTH 100
#define MAX_NUM_KEYS 100

typedef struct {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
} KeyValuePair;

int numKeys = 0;
KeyValuePair database[MAX_NUM_KEYS];

void addKeyValuePair(char* key, char* value) {
    if (numKeys >= MAX_NUM_KEYS) {
        printf("Error: Database is full.\n");
        return;
    }

    strcpy(database[numKeys].key, key);
    strcpy(database[numKeys].value, value);
    numKeys++;
}

void printDatabase() {
    printf("Database:\n");
    for (int i = 0; i < numKeys; i++) {
        printf("%s -> %s\n", database[i].key, database[i].value);
    }
}

void searchKey(char* key) {
    for (int i = 0; i < numKeys; i++) {
        if (strcmp(database[i].key, key) == 0) {
            printf("%s -> %s\n", key, database[i].value);
        }
    }
}

int main() {
    addKeyValuePair("apple", "fruit");
    addKeyValuePair("banana", "fruit");
    addKeyValuePair("carrot", "vegetable");
    addKeyValuePair("durian", "fruit");

    printDatabase();

    searchKey("apple");
    searchKey("banana");
    searchKey("carrot");
    searchKey("durian");

    return 0;
}