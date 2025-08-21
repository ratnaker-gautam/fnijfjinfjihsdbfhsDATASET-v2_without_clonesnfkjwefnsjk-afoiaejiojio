//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_LENGTH 100
#define MAX_VALUE_LENGTH 1000

typedef struct {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
} Record;

typedef struct {
    int count;
    Record records[100];
} Index;

void initialize_index(Index *index) {
    index->count = 0;
}

int compare_records(const void *a, const void *b) {
    Record *record_a = (Record *)a;
    Record *record_b = (Record *)b;

    return strcmp(record_a->key, record_b->key);
}

void add_record(Index *index, const char *key, const char *value) {
    if (index->count == 100) {
        printf("Index is full!\n");
        return;
    }

    Record record;
    strncpy(record.key, key, MAX_KEY_LENGTH);
    strncpy(record.value, value, MAX_VALUE_LENGTH);

    index->records[index->count++] = record;
    qsort(index->records, index->count, sizeof(Record), compare_records);
}

void search_index(Index *index, const char *key) {
    int low = 0;
    int high = index->count - 1;

    while (low <= high) {
        int mid = low + (high - low) / 2;
        int cmp = strcmp(index->records[mid].key, key);

        if (cmp == 0) {
            printf("Found record with key '%s': %s\n", key, index->records[mid].value);
            return;
        } else if (cmp < 0) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }

    printf("No record found with key '%s'.\n", key);
}

int main() {
    Index index;
    initialize_index(&index);

    add_record(&index, "John", "Doe");
    add_record(&index, "Jane", "Doe");
    add_record(&index, "Alice", "Wonderland");

    search_index(&index, "John");
    search_index(&index, "Jane");
    search_index(&index, "Alice");
    search_index(&index, "Bob");

    return 0;
}