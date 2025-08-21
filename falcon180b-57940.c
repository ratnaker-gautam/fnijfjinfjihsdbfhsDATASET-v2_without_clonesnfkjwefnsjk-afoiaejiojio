//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_SIZE 100
#define MAX_VALUE_SIZE 1000

typedef struct {
    char key[MAX_KEY_SIZE];
    char value[MAX_VALUE_SIZE];
} IndexEntry;

typedef struct {
    int size;
    IndexEntry entries[MAX_KEY_SIZE];
} Index;

void initIndex(Index* index) {
    index->size = 0;
}

int addEntry(Index* index, const char* key, const char* value) {
    if (index->size >= MAX_KEY_SIZE) {
        return -1;
    }

    int i = index->size;
    strcpy(index->entries[i].key, key);
    strcpy(index->entries[i].value, value);
    index->size++;

    return i;
}

int searchEntry(Index* index, const char* key) {
    for (int i = 0; i < index->size; i++) {
        if (strcmp(index->entries[i].key, key) == 0) {
            return i;
        }
    }

    return -1;
}

int main() {
    Index index;
    initIndex(&index);

    addEntry(&index, "John Doe", "john.doe@example.com");
    addEntry(&index, "Jane Doe", "jane.doe@example.com");

    int entryId = searchEntry(&index, "John Doe");
    if (entryId!= -1) {
        printf("Found entry: %s -> %s\n", index.entries[entryId].key, index.entries[entryId].value);
    } else {
        printf("Entry not found\n");
    }

    return 0;
}