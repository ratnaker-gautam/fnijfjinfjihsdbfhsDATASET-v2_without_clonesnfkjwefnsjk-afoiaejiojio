//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_LENGTH 100
#define MAX_VALUE_LENGTH 1000
#define MAX_INDEX_ENTRIES 1000

typedef struct {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
} Entry;

typedef struct {
    Entry entries[MAX_INDEX_ENTRIES];
    int num_entries;
} Index;

void create_index(Index *index) {
    index->num_entries = 0;
}

int add_entry(Index *index, char *key, char *value) {
    if (index->num_entries >= MAX_INDEX_ENTRIES) {
        return -1;
    }

    strcpy(index->entries[index->num_entries].key, key);
    strcpy(index->entries[index->num_entries].value, value);

    index->num_entries++;

    return 0;
}

void print_index(Index *index) {
    printf("Index:\n");
    for (int i = 0; i < index->num_entries; i++) {
        printf("Key: %s\nValue: %s\n", index->entries[i].key, index->entries[i].value);
    }
}

int main() {
    Index index;
    create_index(&index);

    add_entry(&index, "apple", "fruit");
    add_entry(&index, "banana", "fruit");
    add_entry(&index, "carrot", "vegetable");

    print_index(&index);

    return 0;
}