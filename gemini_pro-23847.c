//GEMINI-pro DATASET v1.0 Category: Database Indexing System ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INDEX_SIZE 1024
#define MAX_INDEX_ENTRIES 100

typedef struct index_entry_t {
    char *key;
    void *value;
} index_entry_t;

typedef struct index_t {
    char *name;
    int size;
    int num_entries;
    index_entry_t *entries;
} index_t;

index_t *create_index(char *name) {
    index_t *index = malloc(sizeof(index_t));
    if (!index) {
        return NULL;
    }

    index->name = strdup(name);
    if (!index->name) {
        free(index);
        return NULL;
    }

    index->size = MAX_INDEX_SIZE;
    index->num_entries = 0;
    index->entries = malloc(sizeof(index_entry_t) * MAX_INDEX_ENTRIES);
    if (!index->entries) {
        free(index->name);
        free(index);
        return NULL;
    }

    return index;
}

void destroy_index(index_t *index) {
    if (!index) {
        return;
    }

    for (int i = 0; i < index->num_entries; i++) {
        free(index->entries[i].key);
        free(index->entries[i].value);
    }

    free(index->entries);
    free(index->name);
    free(index);
}

int add_to_index(index_t *index, char *key, void *value) {
    if (!index || !key) {
        return -1;
    }

    if (index->num_entries >= MAX_INDEX_ENTRIES) {
        return -1;
    }

    index->entries[index->num_entries].key = strdup(key);
    if (!index->entries[index->num_entries].key) {
        return -1;
    }

    index->entries[index->num_entries].value = value;

    index->num_entries++;

    return 0;
}

void *get_from_index(index_t *index, char *key) {
    if (!index || !key) {
        return NULL;
    }

    for (int i = 0; i < index->num_entries; i++) {
        if (strcmp(index->entries[i].key, key) == 0) {
            return index->entries[i].value;
        }
    }

    return NULL;
}

int main() {
    index_t *index = create_index("my_index");
    if (!index) {
        return -1;
    }

    // Add some entries to the index
    add_to_index(index, "key1", "value1");
    add_to_index(index, "key2", "value2");
    add_to_index(index, "key3", "value3");

    // Get a value from the index
    char *value = get_from_index(index, "key2");
    if (!value) {
        return -1;
    }

    printf("%s\n", value);

    // Destroy the index
    destroy_index(index);

    return 0;
}