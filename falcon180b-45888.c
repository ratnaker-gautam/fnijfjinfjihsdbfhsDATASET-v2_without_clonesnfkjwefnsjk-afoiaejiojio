//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 1000
#define MAX_KEY_LEN 50
#define MAX_VALUE_LEN 100

typedef struct {
    char key[MAX_KEY_LEN];
    char value[MAX_VALUE_LEN];
    int count;
} IndexEntry;

typedef struct {
    IndexEntry entries[MAX_ENTRIES];
    int numEntries;
} Index;

void initIndex(Index *index) {
    index->numEntries = 0;
}

int addEntry(Index *index, char *key, char *value) {
    int i;
    for (i = 0; i < index->numEntries; i++) {
        if (strcmp(index->entries[i].key, key) == 0) {
            index->entries[i].count++;
            return i;
        }
    }
    if (index->numEntries >= MAX_ENTRIES) {
        printf("Error: Index is full.\n");
        return -1;
    }
    strcpy(index->entries[index->numEntries].key, key);
    strcpy(index->entries[index->numEntries].value, value);
    index->entries[index->numEntries].count = 1;
    index->numEntries++;
    return index->numEntries - 1;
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

void printIndex(Index *index) {
    int i;
    for (i = 0; i < index->numEntries; i++) {
        printf("%s %d\n", index->entries[i].key, index->entries[i].count);
    }
}

int main() {
    Index index;
    initIndex(&index);
    addEntry(&index, "apple", "fruit");
    addEntry(&index, "orange", "fruit");
    addEntry(&index, "banana", "fruit");
    addEntry(&index, "carrot", "vegetable");
    addEntry(&index, "tomato", "vegetable");
    addEntry(&index, "potato", "vegetable");
    printIndex(&index);
    int entryIndex = searchEntry(&index, "apple");
    if (entryIndex!= -1) {
        printf("Found entry: %s\n", index.entries[entryIndex].value);
    } else {
        printf("Entry not found.\n");
    }
    return 0;
}