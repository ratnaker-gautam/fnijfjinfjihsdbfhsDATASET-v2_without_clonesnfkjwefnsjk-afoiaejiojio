//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_LENGTH 32
#define MAX_VALUE_LENGTH 256
#define MAX_INDEX_SIZE 10000

typedef struct {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
} index_entry_t;

typedef struct {
    index_entry_t entries[MAX_INDEX_SIZE];
    int num_entries;
} index_t;

int index_init(index_t* index) {
    memset(index, 0, sizeof(index_t));
    return 0;
}

int index_insert(index_t* index, const char* key, const char* value) {
    if (index->num_entries >= MAX_INDEX_SIZE) {
        printf("Error: Index is full.\n");
        return -1;
    }

    index_entry_t* entry = &index->entries[index->num_entries];
    strncpy(entry->key, key, MAX_KEY_LENGTH);
    strncpy(entry->value, value, MAX_VALUE_LENGTH);
    index->num_entries++;

    return 0;
}

int index_search(index_t* index, const char* key, char* value) {
    int i;
    for (i = 0; i < index->num_entries; i++) {
        if (strcmp(index->entries[i].key, key) == 0) {
            strcpy(value, index->entries[i].value);
            return 0;
        }
    }

    printf("Error: Key not found.\n");
    return -1;
}

int main() {
    index_t index;
    index_init(&index);

    index_insert(&index, "name", "John Doe");
    index_insert(&index, "age", "30");
    index_insert(&index, "address", "123 Main St");

    char value[MAX_VALUE_LENGTH];
    index_search(&index, "name", value);
    printf("Name: %s\n", value);

    index_search(&index, "address", value);
    printf("Address: %s\n", value);

    index_search(&index, "unknown", value);
    printf("Unknown: %s\n", value);

    return 0;
}