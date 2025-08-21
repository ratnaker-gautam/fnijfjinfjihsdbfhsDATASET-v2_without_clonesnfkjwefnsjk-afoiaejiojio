//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_LENGTH 50
#define MAX_VALUE_LENGTH 100
#define MAX_INDEX_SIZE 1000

typedef struct {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
} IndexEntry;

typedef struct {
    IndexEntry entries[MAX_INDEX_SIZE];
    int numEntries;
} Index;

void initIndex(Index *index) {
    index->numEntries = 0;
}

int addEntry(Index *index, char *key, char *value) {
    if (index->numEntries >= MAX_INDEX_SIZE) {
        return -1;
    }

    strcpy(index->entries[index->numEntries].key, key);
    strcpy(index->entries[index->numEntries].value, value);
    index->numEntries++;

    return 0;
}

int searchIndex(Index *index, char *key, char *value) {
    for (int i = 0; i < index->numEntries; i++) {
        if (strcmp(index->entries[i].key, key) == 0) {
            strcpy(value, index->entries[i].value);
            return 0;
        }
    }

    return -1;
}

int main() {
    Index index;
    initIndex(&index);

    addEntry(&index, "John", "Doe");
    addEntry(&index, "Jane", "Doe");
    addEntry(&index, "Bob", "Smith");

    char value[MAX_VALUE_LENGTH];
    searchIndex(&index, "Jane", value);
    printf("Value for Jane: %s\n", value);

    return 0;
}