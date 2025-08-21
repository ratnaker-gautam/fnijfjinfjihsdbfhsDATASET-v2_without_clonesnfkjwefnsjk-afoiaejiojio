//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_ENTRIES 100
#define MAX_ENTRY_LENGTH 1000

typedef struct {
    char date[11];
    char entry[MAX_ENTRY_LENGTH];
} Entry;

Entry entries[MAX_ENTRIES];
int num_entries = 0;

void add_entry(char* entry) {
    if (num_entries == MAX_ENTRIES) {
        printf("Error: Maximum number of entries reached.\n");
        return;
    }
    
    time_t now = time(NULL);
    strftime(entries[num_entries].date, 11, "%Y-%m-%d", localtime(&now));
    strcpy(entries[num_entries].entry, entry);
    num_entries++;
}

void display_entries() {
    if (num_entries == 0) {
        printf("No entries found.\n");
        return;
    }
    
    printf("Date\tEntry\n");
    for (int i = 0; i < num_entries; i++) {
        printf("%s\t%s\n", entries[i].date, entries[i].entry);
    }
}

void search_entries(char* keyword) {
    if (num_entries == 0) {
        printf("No entries found.\n");
        return;
    }
    
    printf("Search results:\n");
    for (int i = 0; i < num_entries; i++) {
        if (strstr(entries[i].entry, keyword)) {
            printf("%s\t%s\n", entries[i].date, entries[i].entry);
        }
    }
}

int main() {
    add_entry("Created digital diary program.");
    add_entry("Went for a walk in the park.");
    add_entry("Had lunch with friends.");
    display_entries();
    search_entries("walk");
    return 0;
}