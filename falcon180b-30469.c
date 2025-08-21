//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_ENTRIES 100
#define MAX_ENTRY_LENGTH 1000

typedef struct {
    time_t timestamp;
    char entry[MAX_ENTRY_LENGTH];
} Entry;

Entry entries[MAX_ENTRIES];
int num_entries = 0;

void add_entry(char* new_entry) {
    if (num_entries >= MAX_ENTRIES) {
        printf("Error: maximum number of entries reached.\n");
        return;
    }
    time_t now = time(NULL);
    strncpy(entries[num_entries].entry, new_entry, MAX_ENTRY_LENGTH);
    entries[num_entries].timestamp = now;
    num_entries++;
    printf("Entry added.\n");
}

void view_entries() {
    if (num_entries == 0) {
        printf("No entries yet.\n");
        return;
    }
    printf("Entries:\n");
    for (int i = 0; i < num_entries; i++) {
        printf("%s (%ld)\n", entries[i].entry, entries[i].timestamp);
    }
}

void search_entries(char* search_term) {
    if (num_entries == 0) {
        printf("No entries yet.\n");
        return;
    }
    printf("Search results:\n");
    for (int i = 0; i < num_entries; i++) {
        if (strstr(entries[i].entry, search_term)) {
            printf("%s (%ld)\n", entries[i].entry, entries[i].timestamp);
        }
    }
}

int main() {
    srand(time(NULL));
    add_entry("First entry!");
    add_entry("Second entry!");
    view_entries();
    search_entries("entry");
    return 0;
}