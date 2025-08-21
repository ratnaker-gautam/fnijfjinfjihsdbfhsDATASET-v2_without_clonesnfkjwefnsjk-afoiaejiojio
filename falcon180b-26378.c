//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ENTRIES 1000
#define MAX_ENTRY_LEN 1000

typedef struct {
    char date[11];
    char entry[MAX_ENTRY_LEN];
} Entry;

Entry entries[MAX_ENTRIES];
int num_entries = 0;

// Function to add a new entry to the diary
void add_entry(char* date, char* entry) {
    strcpy(entries[num_entries].date, date);
    strcpy(entries[num_entries].entry, entry);
    num_entries++;
}

// Function to display all entries in the diary
void display_entries() {
    printf("Digital Diary\n");
    printf("=================\n");
    for (int i = 0; i < num_entries; i++) {
        printf("%s - %s\n", entries[i].date, entries[i].entry);
    }
}

// Function to search for a specific entry in the diary
void search_entry(char* search_query) {
    int found = 0;
    for (int i = 0; i < num_entries; i++) {
        if (strcmp(entries[i].entry, search_query) == 0) {
            printf("%s - %s\n", entries[i].date, entries[i].entry);
            found = 1;
        }
    }
    if (!found) {
        printf("Entry not found.\n");
    }
}

// Function to delete a specific entry from the diary
void delete_entry(char* date) {
    for (int i = 0; i < num_entries; i++) {
        if (strcmp(entries[i].date, date) == 0) {
            memmove(&entries[i], &entries[i + 1], sizeof(Entry) * (num_entries - i - 1));
            num_entries--;
            break;
        }
    }
}

int main() {
    add_entry("2022-01-01", "Happy New Year!");
    add_entry("2022-01-02", "Bought a new book.");
    display_entries();
    search_entry("book");
    delete_entry("2022-01-02");
    display_entries();
    return 0;
}