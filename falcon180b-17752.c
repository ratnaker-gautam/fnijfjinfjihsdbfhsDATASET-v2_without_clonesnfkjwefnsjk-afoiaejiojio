//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_LENGTH 100
#define MAX_VALUE_LENGTH 1000
#define MAX_INDEX_SIZE 1000

typedef struct {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
} Record;

typedef struct {
    Record records[MAX_INDEX_SIZE];
    int size;
} Index;

int compare(const void *a, const void *b) {
    Record *recordA = (Record *)a;
    Record *recordB = (Record *)b;

    int result = strcmp(recordA->key, recordB->key);

    if (result == 0) {
        result = strcmp(recordA->value, recordB->value);
    }

    return result;
}

void addRecord(Index *index, char *key, char *value) {
    if (index->size >= MAX_INDEX_SIZE) {
        printf("Index is full.\n");
        return;
    }

    Record record;
    strcpy(record.key, key);
    strcpy(record.value, value);

    int i;
    for (i = 0; i < index->size; i++) {
        if (strcmp(index->records[i].key, key) == 0) {
            strcpy(index->records[i].value, value);
            return;
        }
    }

    index->records[index->size++] = record;
    qsort(index->records, index->size, sizeof(Record), compare);
}

void searchRecord(Index *index, char *key) {
    int i;
    for (i = 0; i < index->size; i++) {
        if (strcmp(index->records[i].key, key) == 0) {
            printf("Value: %s\n", index->records[i].value);
            return;
        }
    }

    printf("Record not found.\n");
}

int main() {
    Index index;
    index.size = 0;

    addRecord(&index, "John", "Doe");
    addRecord(&index, "Jane", "Doe");
    addRecord(&index, "Alice", "Wonderland");

    searchRecord(&index, "John");
    searchRecord(&index, "Bob");

    return 0;
}