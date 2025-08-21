//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_LENGTH 50
#define MAX_VALUE_LENGTH 100
#define MAX_NUM_KEYS 100

typedef struct {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
} IndexEntry;

typedef struct {
    IndexEntry entries[MAX_NUM_KEYS];
    int numEntries;
} Index;

void initializeIndex(Index *index) {
    index->numEntries = 0;
}

int searchIndex(Index *index, char *key) {
    int i;
    for (i = 0; i < index->numEntries; i++) {
        if (strcmp(index->entries[i].key, key) == 0) {
            return i;
        }
    }
    return -1;
}

void addEntry(Index *index, char *key, char *value) {
    if (index->numEntries >= MAX_NUM_KEYS) {
        printf("Error: Index is full.\n");
        return;
    }
    int i = searchIndex(index, key);
    if (i >= 0) {
        printf("Warning: Key already exists in index.\n");
        strcpy(index->entries[i].value, value);
    } else {
        strcpy(index->entries[index->numEntries].key, key);
        strcpy(index->entries[index->numEntries].value, value);
        index->numEntries++;
    }
}

void printIndex(Index *index) {
    printf("Index:\n");
    printf("------\n");
    int i;
    for (i = 0; i < index->numEntries; i++) {
        printf("%s -> %s\n", index->entries[i].key, index->entries[i].value);
    }
}

int main() {
    Index index;
    initializeIndex(&index);
    addEntry(&index, "apple", "red");
    addEntry(&index, "banana", "yellow");
    addEntry(&index, "cherry", "red");
    printIndex(&index);
    return 0;
}