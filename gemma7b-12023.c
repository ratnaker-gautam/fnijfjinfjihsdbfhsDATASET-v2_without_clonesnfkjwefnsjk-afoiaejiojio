//Gemma-7B DATASET v1.0 Category: Database Indexing System ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INDEX_ENTRIES 10

typedef struct IndexEntry {
    char key[MAX_INDEX_ENTRIES];
    int data_index;
} IndexEntry;

IndexEntry index_entries[MAX_INDEX_ENTRIES];

void insert_index_entry(char key, int data_index) {
    for (int i = 0; i < MAX_INDEX_ENTRIES; i++) {
        if (index_entries[i].key[0] == '\0') {
            strcpy(index_entries[i].key, key);
            index_entries[i].data_index = data_index;
            return;
        }
    }

    printf("Error: Index is full!\n");
    exit(1);
}

int search_index_entry(char key) {
    for (int i = 0; i < MAX_INDEX_ENTRIES; i++) {
        if (strcmp(index_entries[i].key, key) == 0) {
            return index_entries[i].data_index;
        }
    }

    return -1;
}

int main() {
    insert_index_entry("John Doe", 10);
    insert_index_entry("Jane Doe", 20);
    insert_index_entry("Peter Pan", 30);

    int data_index = search_index_entry("Jane Doe");
    if (data_index != -1) {
        printf("Data index for Jane Doe is: %d\n", data_index);
    } else {
        printf("Key not found!\n");
    }

    return 0;
}