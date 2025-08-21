//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_LENGTH 100
#define MAX_VALUE_LENGTH 1000
#define MAX_INDEX_ENTRIES 10000

typedef struct {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
} Entry;

typedef struct {
    Entry entries[MAX_INDEX_ENTRIES];
    int num_entries;
} Index;

void init_index(Index *index) {
    index->num_entries = 0;
}

void add_entry(Index *index, char *key, char *value) {
    Entry *entry = &index->entries[index->num_entries];
    strncpy(entry->key, key, MAX_KEY_LENGTH);
    strncpy(entry->value, value, MAX_VALUE_LENGTH);
    index->num_entries++;
}

void print_entry(Entry *entry) {
    printf("Key: %s\nValue: %s\n", entry->key, entry->value);
}

void print_index(Index *index) {
    for (int i = 0; i < index->num_entries; i++) {
        print_entry(&index->entries[i]);
    }
}

int main() {
    Index index;
    init_index(&index);

    add_entry(&index, "John", "25");
    add_entry(&index, "Jane", "30");
    add_entry(&index, "Bob", "40");

    print_index(&index);

    char *key = "John";
    int index_entry = 0;

    for (int i = 0; i < index.num_entries; i++) {
        if (strcmp(key, index.entries[i].key) == 0) {
            index_entry = i;
            break;
        }
    }

    if (index_entry >= 0) {
        print_entry(&index.entries[index_entry]);
    } else {
        printf("Entry not found.\n");
    }

    return 0;
}