//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_SIZE 1000
#define MAX_VALUE_SIZE 1000000
#define MAX_NUM_KEYS 1000000

typedef struct {
    char key[MAX_KEY_SIZE];
    char value[MAX_VALUE_SIZE];
} entry_t;

typedef struct {
    int num_entries;
    entry_t entries[MAX_NUM_KEYS];
} index_t;

void init_index(index_t *index) {
    index->num_entries = 0;
    for (int i = 0; i < MAX_NUM_KEYS; i++) {
        strcpy(index->entries[i].key, "");
        strcpy(index->entries[i].value, "");
    }
}

void add_entry(index_t *index, char *key, char *value) {
    for (int i = 0; i < index->num_entries; i++) {
        if (strcmp(index->entries[i].key, key) == 0) {
            strcpy(index->entries[i].value, value);
            return;
        }
    }
    strcpy(index->entries[index->num_entries].key, key);
    strcpy(index->entries[index->num_entries].value, value);
    index->num_entries++;
}

void search_index(index_t *index, char *key, char *result, int result_size) {
    for (int i = 0; i < index->num_entries; i++) {
        if (strcmp(index->entries[i].key, key) == 0) {
            strncpy(result, index->entries[i].value, result_size);
            return;
        }
    }
    strcpy(result, "");
}

int main() {
    index_t index;
    init_index(&index);

    add_entry(&index, "apple", "red");
    add_entry(&index, "banana", "yellow");
    add_entry(&index, "cherry", "red");

    char result[MAX_VALUE_SIZE];
    search_index(&index, "apple", result, MAX_VALUE_SIZE);
    printf("Result for apple: %s\n", result);

    search_index(&index, "orange", result, MAX_VALUE_SIZE);
    printf("Result for orange: %s\n", result);

    return 0;
}