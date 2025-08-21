//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_KEY_SIZE 100
#define MAX_VALUE_SIZE 200
#define MAX_INDEX_SIZE 10
#define MAX_INDEX_ENTRIES 100

typedef struct {
    char key[MAX_KEY_SIZE];
    char value[MAX_VALUE_SIZE];
} IndexEntry;

typedef struct {
    IndexEntry entries[MAX_INDEX_ENTRIES];
    int numEntries;
} Index;

void createIndex(Index* index) {
    index->numEntries = 0;
}

void addEntry(Index* index, char* key, char* value) {
    IndexEntry entry = {
       .key = key,
       .value = value
    };

    if (index->numEntries >= MAX_INDEX_ENTRIES) {
        printf("Index is full\n");
        return;
    }

    index->entries[index->numEntries++] = entry;
}

bool searchIndex(Index* index, char* key, char* value) {
    for (int i = 0; i < index->numEntries; i++) {
        if (strcmp(index->entries[i].key, key) == 0) {
            strcpy(value, index->entries[i].value);
            return true;
        }
    }

    return false;
}

int main() {
    Index index;
    createIndex(&index);

    addEntry(&index, "name", "John");
    addEntry(&index, "age", "25");

    char* name = (char*) malloc(MAX_VALUE_SIZE);
    char* age = (char*) malloc(MAX_VALUE_SIZE);

    searchIndex(&index, "name", name);
    searchIndex(&index, "age", age);

    printf("Name: %s\n", name);
    printf("Age: %s\n", age);

    return 0;
}