//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 1000
#define MAX_ENTRY_LENGTH 1000

typedef struct {
    char date[11];
    char entry[MAX_ENTRY_LENGTH];
} Entry;

Entry entries[MAX_ENTRIES];
int num_entries = 0;

void add_entry(char* date, char* entry) {
    if (num_entries >= MAX_ENTRIES) {
        printf("Error: maximum number of entries reached.\n");
        return;
    }

    strncpy(entries[num_entries].date, date, 11);
    strncpy(entries[num_entries].entry, entry, MAX_ENTRY_LENGTH);
    num_entries++;
}

void view_entries() {
    for (int i = 0; i < num_entries; i++) {
        printf("%s - %s\n", entries[i].date, entries[i].entry);
    }
}

void delete_entry(char* date) {
    for (int i = 0; i < num_entries; i++) {
        if (strcmp(entries[i].date, date) == 0) {
            for (int j = i; j < num_entries - 1; j++) {
                strncpy(entries[j].date, entries[j+1].date, 11);
                strncpy(entries[j].entry, entries[j+1].entry, MAX_ENTRY_LENGTH);
            }
            num_entries--;
            break;
        }
    }
}

int main() {
    add_entry("2022-01-01", "Hello, world!");
    add_entry("2022-01-02", "This is my first diary entry.");

    view_entries();

    delete_entry("2022-01-01");

    view_entries();

    return 0;
}