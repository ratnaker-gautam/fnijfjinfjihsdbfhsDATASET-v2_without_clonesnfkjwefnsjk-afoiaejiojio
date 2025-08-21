//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_SIZE 100
#define MAX_VALUE_SIZE 1000
#define MAX_INDEX_SIZE 1000

typedef struct {
    char key[MAX_KEY_SIZE];
    char value[MAX_VALUE_SIZE];
} Record;

typedef struct {
    Record record;
    int index;
} IndexEntry;

typedef struct {
    IndexEntry entries[MAX_INDEX_SIZE];
    int count;
} Index;

void initIndex(Index *index) {
    index->count = 0;
}

int compareKeys(const void *a, const void *b) {
    Record *recordA = (Record *)a;
    Record *recordB = (Record *)b;

    return strcmp(recordA->key, recordB->key);
}

int compareValues(const void *a, const void *b) {
    Record *recordA = (Record *)a;
    Record *recordB = (Record *)b;

    return strcmp(recordA->value, recordB->value);
}

void addEntry(Index *index, char *key, char *value) {
    Record record;

    strncpy(record.key, key, MAX_KEY_SIZE);
    strncpy(record.value, value, MAX_VALUE_SIZE);

    IndexEntry entry = {.record = record,.index = index->count};

    qsort(index->entries, index->count, sizeof(IndexEntry), compareKeys);

    index->entries[index->count++] = entry;
}

void printEntries(Index *index, int start, int count) {
    for (int i = start; i < start + count && i < index->count; i++) {
        Record record = index->entries[i].record;

        printf("Key: %s, Value: %s\n", record.key, record.value);
    }
}

int main() {
    Index index;

    initIndex(&index);

    addEntry(&index, "John", "Doe");
    addEntry(&index, "Jane", "Doe");
    addEntry(&index, "Bob", "Smith");
    addEntry(&index, "Alice", "Smith");

    printEntries(&index, 0, 2);

    return 0;
}