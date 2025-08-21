//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INDEX_SIZE 1000
#define MAX_KEY_SIZE 100
#define MAX_VALUE_SIZE 1000

typedef struct {
    char key[MAX_KEY_SIZE];
    int value_size;
    char value[MAX_VALUE_SIZE];
} IndexEntry;

typedef struct {
    int num_entries;
    IndexEntry entries[MAX_INDEX_SIZE];
} Index;

void init_index(Index *index) {
    index->num_entries = 0;
}

int add_entry(Index *index, char *key, char *value) {
    IndexEntry entry;
    strncpy(entry.key, key, MAX_KEY_SIZE);
    entry.value_size = strlen(value);
    strncpy(entry.value, value, MAX_VALUE_SIZE);

    if (index->num_entries >= MAX_INDEX_SIZE) {
        printf("Error: Index is full.\n");
        return -1;
    }

    index->entries[index->num_entries++] = entry;
    return 0;
}

int search_index(Index *index, char *key, char **value_ptr) {
    int i;
    for (i = 0; i < index->num_entries; i++) {
        if (strcmp(index->entries[i].key, key) == 0) {
            *value_ptr = index->entries[i].value;
            return 0;
        }
    }
    return -1;
}

int main() {
    Index index;
    init_index(&index);

    add_entry(&index, "apple", "red");
    add_entry(&index, "banana", "yellow");
    add_entry(&index, "cherry", "red");

    char *value;
    search_index(&index, "apple", &value);
    printf("Value for 'apple': %s\n", value);

    search_index(&index, "mango", &value);
    if (value == NULL) {
        printf("No value found for'mango'.\n");
    }

    return 0;
}