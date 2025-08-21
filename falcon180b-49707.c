//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEYS 10
#define MAX_KEY_SIZE 50
#define MAX_VALUE_SIZE 1000
#define MAX_NUM_VALUES 1000

typedef struct {
    char key[MAX_KEY_SIZE];
    char value[MAX_VALUE_SIZE];
} IndexEntry;

typedef struct {
    int numEntries;
    IndexEntry entries[MAX_NUM_VALUES];
} Index;

void initIndex(Index *index) {
    index->numEntries = 0;
}

void addEntry(Index *index, char *key, char *value) {
    if (index->numEntries >= MAX_NUM_VALUES) {
        printf("Index is full.\n");
        return;
    }

    IndexEntry entry;
    strcpy(entry.key, key);
    strcpy(entry.value, value);

    index->entries[index->numEntries++] = entry;
}

void printIndex(Index *index) {
    printf("Index:\n");
    for (int i = 0; i < index->numEntries; i++) {
        printf("%s: %s\n", index->entries[i].key, index->entries[i].value);
    }
}

int main() {
    Index index;
    initIndex(&index);

    addEntry(&index, "apple", "red");
    addEntry(&index, "banana", "yellow");
    addEntry(&index, "cherry", "red");
    addEntry(&index, "date", "brown");
    addEntry(&index, "elderberry", "purple");
    addEntry(&index, "fig", "green");
    addEntry(&index, "grape", "green");
    addEntry(&index, "honeydew", "green");
    addEntry(&index, "kiwi", "brown");
    addEntry(&index, "lemon", "yellow");

    printIndex(&index);

    return 0;
}