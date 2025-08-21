//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_LENGTH 100
#define MAX_VALUE_LENGTH 1000
#define MAX_NUM_ENTRIES 1000

typedef struct entry {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
} Entry;

typedef struct index {
    int num_entries;
    Entry entries[MAX_NUM_ENTRIES];
} Index;

void create_index(Index *index) {
    index->num_entries = 0;
    for (int i = 0; i < MAX_NUM_ENTRIES; i++) {
        strcpy(index->entries[i].key, "");
        strcpy(index->entries[i].value, "");
    }
}

int add_entry(Index *index, char *key, char *value) {
    for (int i = 0; i < index->num_entries; i++) {
        if (strcmp(index->entries[i].key, key) == 0) {
            // Entry already exists, update value
            strcpy(index->entries[i].value, value);
            return 1;
        }
    }

    // Add new entry
    if (index->num_entries >= MAX_NUM_ENTRIES) {
        printf("Error: Index is full\n");
        return 0;
    }

    strcpy(index->entries[index->num_entries].key, key);
    strcpy(index->entries[index->num_entries].value, value);
    index->num_entries++;

    return 1;
}

int search_index(Index *index, char *key) {
    for (int i = 0; i < index->num_entries; i++) {
        if (strcmp(index->entries[i].key, key) == 0) {
            // Entry found
            printf("%s = %s\n", key, index->entries[i].value);
            return 1;
        }
    }

    // Entry not found
    printf("Error: Entry not found\n");
    return 0;
}

int main() {
    Index index;
    create_index(&index);

    add_entry(&index, "name", "John Doe");
    add_entry(&index, "age", "30");
    add_entry(&index, "city", "New York");

    search_index(&index, "name");
    search_index(&index, "age");
    search_index(&index, "city");

    return 0;
}