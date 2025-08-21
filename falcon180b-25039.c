//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_LENGTH 100
#define MAX_VALUE_LENGTH 1000
#define MAX_INDEX_SIZE 1000

typedef struct {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
} Entry;

typedef struct {
    Entry entries[MAX_INDEX_SIZE];
    int num_entries;
} Index;

Index *create_index() {
    Index *index = (Index *)malloc(sizeof(Index));
    if (index == NULL) {
        printf("Error: Could not allocate memory for index.\n");
        exit(1);
    }
    index->num_entries = 0;
    return index;
}

void destroy_index(Index *index) {
    free(index);
}

void add_entry(Index *index, char *key, char *value) {
    if (index->num_entries >= MAX_INDEX_SIZE) {
        printf("Error: Index is full.\n");
        exit(1);
    }
    strncpy(index->entries[index->num_entries].key, key, MAX_KEY_LENGTH);
    strncpy(index->entries[index->num_entries].value, value, MAX_VALUE_LENGTH);
    index->num_entries++;
}

void search_index(Index *index, char *key, char *value) {
    int i;
    for (i = 0; i < index->num_entries; i++) {
        if (strcmp(index->entries[i].key, key) == 0) {
            strcpy(value, index->entries[i].value);
            return;
        }
    }
    printf("Error: Key not found in index.\n");
}

int main() {
    Index *index = create_index();
    add_entry(index, "apple", "red");
    add_entry(index, "banana", "yellow");
    search_index(index, "apple", "color");
    destroy_index(index);
    return 0;
}