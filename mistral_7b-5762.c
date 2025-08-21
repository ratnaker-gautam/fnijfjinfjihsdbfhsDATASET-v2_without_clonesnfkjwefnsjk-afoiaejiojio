//MISTRAL-7B DATASET v1.0 Category: Performance-Critical Component ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TABLE_SIZE 101
#define HASH_FUNCTION(key, i) (key % TABLE_SIZE + i)

typedef struct Entry {
    char key[32];
    int value;
    struct Entry *next;
} Entry;

Entry *table[TABLE_SIZE];

void hash_table_init() {
    for (int i = 0; i < TABLE_SIZE; ++i) {
        table[i] = NULL;
    }
}

int hash_table_insert(const char *key, int value) {
    int hash = HASH_FUNCTION(strlen(key), 0);
    Entry *entry = calloc(1, sizeof(Entry));
    strcpy(entry->key, key);
    entry->value = value;
    entry->next = table[hash];
    table[hash] = entry;
    return 1;
}

int hash_table_lookup(const char *key, int *value) {
    int hash = HASH_FUNCTION(strlen(key), 0);
    Entry *entry = table[hash];

    while (entry != NULL) {
        if (strcmp(entry->key, key) == 0) {
            *value = entry->value;
            return 1;
        }
        entry = entry->next;
    }

    *value = -1;
    return 0;
}

int main() {
    hash_table_init();

    for (int i = 0; i < 10; ++i) {
        hash_table_insert("key_", i);
    }

    int value;

    for (int i = 0; i < 10; ++i) {
        if (hash_table_lookup("key_", &value) != 1) {
            fprintf(stderr, "Error: failed to find 'key_%d'\n", i);
            return 1;
        }
        printf("key_%d: %d\n", i, value);
    }

    return 0;
}