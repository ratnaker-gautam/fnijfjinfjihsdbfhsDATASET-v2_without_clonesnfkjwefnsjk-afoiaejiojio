//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_LEN 100
#define MAX_VALUE_LEN 1000
#define MAX_INDEX_SIZE 1000000
#define MAX_INDEX_ENTRY_SIZE 100
#define MAX_INDEX_KEY_SIZE 200

typedef struct {
    char key[MAX_KEY_LEN];
    int value_size;
    char value[MAX_VALUE_LEN];
} IndexEntry;

typedef struct {
    IndexEntry entries[MAX_INDEX_SIZE];
    int num_entries;
} Index;

void init_index(Index *index) {
    index->num_entries = 0;
}

int add_entry(Index *index, char *key, char *value, int value_size) {
    if (index->num_entries >= MAX_INDEX_SIZE) {
        return -1;
    }

    IndexEntry entry;
    strncpy(entry.key, key, MAX_KEY_LEN);
    entry.value_size = value_size;
    strncpy(entry.value, value, MAX_VALUE_LEN);

    index->entries[index->num_entries++] = entry;

    return 0;
}

int search_index(Index *index, char *key, int *value_size, char *value) {
    int i;
    for (i = 0; i < index->num_entries; i++) {
        if (strcmp(index->entries[i].key, key) == 0) {
            *value_size = index->entries[i].value_size;
            strncpy(value, index->entries[i].value, MAX_VALUE_LEN);
            return 0;
        }
    }

    return -1;
}

int main() {
    Index index;
    init_index(&index);

    add_entry(&index, "apple", "red", 3);
    add_entry(&index, "banana", "yellow", 6);
    add_entry(&index, "cherry", "red", 5);

    char key[MAX_KEY_LEN];
    int value_size;
    char value[MAX_VALUE_LEN];

    strcpy(key, "apple");
    search_index(&index, key, &value_size, value);
    printf("apple: %s\n", value);

    strcpy(key, "banana");
    search_index(&index, key, &value_size, value);
    printf("banana: %s\n", value);

    strcpy(key, "cherry");
    search_index(&index, key, &value_size, value);
    printf("cherry: %s\n", value);

    strcpy(key, "orange");
    search_index(&index, key, &value_size, value);
    printf("orange: %s\n", value);

    return 0;
}