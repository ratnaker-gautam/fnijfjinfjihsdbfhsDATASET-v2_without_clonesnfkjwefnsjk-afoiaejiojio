//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <ctype.h>

#define MAX_ENTRIES 1000
#define MAX_ENTRY_LENGTH 5000

typedef struct {
    char date[11]; // yyyy-mm-dd
    time_t timestamp;
    char entry[MAX_ENTRY_LENGTH];
} Entry;

Entry entries[MAX_ENTRIES];
int num_entries = 0;

void add_entry(char* entry) {
    if (num_entries >= MAX_ENTRIES) {
        printf("Error: maximum number of entries reached.\n");
        return;
    }

    Entry new_entry;
    strcpy(new_entry.entry, entry);
    strftime(new_entry.date, 11, "%Y-%m-%d", localtime(&new_entry.timestamp));
    new_entry.timestamp = time(NULL);

    num_entries++;
    entries[num_entries - 1] = new_entry;
}

void print_entries() {
    if (num_entries == 0) {
        printf("No entries yet.\n");
        return;
    }

    printf("Entries:\n");
    for (int i = 0; i < num_entries; i++) {
        printf("%s - %s\n", entries[i].date, entries[i].entry);
    }
}

void search_entries(char* keyword) {
    if (num_entries == 0) {
        printf("No entries yet.\n");
        return;
    }

    printf("Search results:\n");
    for (int i = 0; i < num_entries; i++) {
        if (strstr(entries[i].entry, keyword)!= NULL) {
            printf("%s - %s\n", entries[i].date, entries[i].entry);
        }
    }
}

int main() {
    srand(time(NULL));

    add_entry("Hello, world!");
    add_entry("Today is a beautiful day.");
    add_entry("I love programming in C.");

    print_entries();

    search_entries("beautiful");

    return 0;
}