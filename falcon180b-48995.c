//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 1000
#define MAX_ENTRY_LENGTH 50
#define MAX_INDEX_LENGTH 20

typedef struct {
    char entry[MAX_ENTRY_LENGTH];
    int index;
} entry_t;

entry_t entries[MAX_ENTRIES];
int num_entries = 0;

void add_entry(char *entry_str, int index) {
    if (num_entries >= MAX_ENTRIES) {
        printf("Error: Maximum number of entries reached.\n");
        return;
    }
    strncpy(entries[num_entries].entry, entry_str, MAX_ENTRY_LENGTH);
    entries[num_entries].index = index;
    num_entries++;
}

void search_index(char *index_str) {
    int i;
    for (i = 0; i < num_entries; i++) {
        if (strncmp(entries[i].entry, index_str, strlen(index_str)) == 0) {
            printf("Entry found: %s\n", entries[i].entry);
            printf("Index: %d\n", entries[i].index);
            return;
        }
    }
    printf("Entry not found.\n");
}

int main() {
    char entry_str[MAX_ENTRY_LENGTH];
    int index_str_len;
    char index_str[MAX_INDEX_LENGTH];
    int i;

    printf("Welcome to the C Database Indexing System!\n");

    while (1) {
        printf("Enter an entry (up to %d characters):\n", MAX_ENTRY_LENGTH - 1);
        fgets(entry_str, MAX_ENTRY_LENGTH, stdin);
        entry_str[strcspn(entry_str, "\n")] = '\0';
        add_entry(entry_str, num_entries);
        printf("Entry added.\n");

        printf("Enter an index (up to %d characters):\n", MAX_INDEX_LENGTH - 1);
        fgets(index_str, MAX_INDEX_LENGTH, stdin);
        index_str_len = strlen(index_str);
        if (index_str_len > 0 && index_str[index_str_len - 1] == '\n') {
            index_str[index_str_len - 1] = '\0';
        }
        search_index(index_str);
    }

    return 0;
}