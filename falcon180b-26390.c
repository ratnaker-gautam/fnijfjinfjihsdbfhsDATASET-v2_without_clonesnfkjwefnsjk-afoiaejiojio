//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INDEX_SIZE 1000
#define MAX_KEY_SIZE 100

typedef struct {
    char key[MAX_KEY_SIZE];
    int value;
} IndexEntry;

typedef struct {
    IndexEntry entries[MAX_INDEX_SIZE];
    int size;
} Index;

void initIndex(Index* index) {
    index->size = 0;
}

int addEntry(Index* index, char* key, int value) {
    if (index->size >= MAX_INDEX_SIZE) {
        return -1;
    }

    IndexEntry entry = {
       .key = strdup(key),
       .value = value
    };

    index->entries[index->size++] = entry;

    return 0;
}

int searchIndex(Index* index, char* key, int* value) {
    for (int i = 0; i < index->size; i++) {
        if (strcmp(index->entries[i].key, key) == 0) {
            *value = index->entries[i].value;
            return 0;
        }
    }

    return -1;
}

int main() {
    Index index;
    initIndex(&index);

    addEntry(&index, "apple", 42);
    addEntry(&index, "banana", 13);
    addEntry(&index, "cherry", 7);

    int value;
    searchIndex(&index, "apple", &value);
    printf("Value for 'apple': %d\n", value);

    searchIndex(&index, "orange", &value);
    printf("Value for 'orange': %d\n", value);

    return 0;
}