//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 10000
#define MAX_ENTRY_LENGTH 100

typedef struct {
    char entry[MAX_ENTRY_LENGTH];
    int index;
} entry_t;

entry_t entries[MAX_ENTRIES];
int num_entries = 0;

void add_entry(char* entry) {
    if (num_entries >= MAX_ENTRIES) {
        printf("Error: too many entries.\n");
        return;
    }

    strncpy(entries[num_entries].entry, entry, MAX_ENTRY_LENGTH);
    entries[num_entries].index = num_entries;
    num_entries++;
}

void display_entries() {
    printf("Entries:\n");
    for (int i = 0; i < num_entries; i++) {
        printf("%d: %s\n", i, entries[i].entry);
    }
}

void search_entries(char* query) {
    int index = -1;

    for (int i = 0; i < num_entries; i++) {
        if (strstr(entries[i].entry, query)!= NULL) {
            index = entries[i].index;
            break;
        }
    }

    if (index == -1) {
        printf("No results found.\n");
    } else {
        printf("Result %d:\n", index);
        printf("%s\n", entries[index].entry);
    }
}

int main() {
    add_entry("Hello, world!");
    add_entry("This is a test.");
    display_entries();
    search_entries("world");
    search_entries("test");
    return 0;
}