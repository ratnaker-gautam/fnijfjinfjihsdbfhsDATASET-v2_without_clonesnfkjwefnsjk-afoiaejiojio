//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_LENGTH 100
#define MAX_VALUE_LENGTH 1000
#define MAX_NUM_KEYS 1000

typedef struct {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
} IndexEntry;

typedef struct {
    IndexEntry entries[MAX_NUM_KEYS];
    int numEntries;
} Index;

void initIndex(Index *index) {
    index->numEntries = 0;
}

int addEntry(Index *index, char *key, char *value) {
    if (index->numEntries >= MAX_NUM_KEYS) {
        return -1;
    }

    strncpy(index->entries[index->numEntries].key, key, MAX_KEY_LENGTH);
    strncpy(index->entries[index->numEntries].value, value, MAX_VALUE_LENGTH);

    index->numEntries++;

    return 0;
}

int searchEntry(Index *index, char *key) {
    int i;

    for (i = 0; i < index->numEntries; i++) {
        if (strcmp(index->entries[i].key, key) == 0) {
            return i;
        }
    }

    return -1;
}

int main() {
    Index index;
    initIndex(&index);

    addEntry(&index, "apple", "red");
    addEntry(&index, "banana", "yellow");
    addEntry(&index, "cherry", "red");

    int index1 = searchEntry(&index, "apple");
    int index2 = searchEntry(&index, "banana");
    int index3 = searchEntry(&index, "cherry");

    if (index1!= -1) {
        printf("Value for key 'apple': %s\n", index.entries[index1].value);
    } else {
        printf("No value found for key 'apple'\n");
    }

    if (index2!= -1) {
        printf("Value for key 'banana': %s\n", index.entries[index2].value);
    } else {
        printf("No value found for key 'banana'\n");
    }

    if (index3!= -1) {
        printf("Value for key 'cherry': %s\n", index.entries[index3].value);
    } else {
        printf("No value found for key 'cherry'\n");
    }

    return 0;
}