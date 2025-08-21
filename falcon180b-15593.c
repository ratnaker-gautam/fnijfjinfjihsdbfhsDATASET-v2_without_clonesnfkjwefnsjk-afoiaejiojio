//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ENTRIES 1000
#define MAX_ENTRY_LENGTH 1000

typedef struct entry {
    time_t timestamp;
    char text[MAX_ENTRY_LENGTH];
} Entry;

void add_entry(Entry* entries, int num_entries, const char* text) {
    if (num_entries >= MAX_ENTRIES) {
        printf("Error: maximum number of entries reached\n");
        return;
    }

    entries[num_entries].timestamp = time(NULL);
    strncpy(entries[num_entries].text, text, MAX_ENTRY_LENGTH);
    num_entries++;
}

void print_entries(Entry* entries, int num_entries) {
    if (num_entries == 0) {
        printf("No entries found\n");
        return;
    }

    for (int i = 0; i < num_entries; i++) {
        printf("%s (%ld)\n", entries[i].text, entries[i].timestamp);
    }
}

int main() {
    Entry entries[MAX_ENTRIES];
    int num_entries = 0;

    while (1) {
        printf("Enter text for diary entry:\n");
        fgets(entries[num_entries].text, MAX_ENTRY_LENGTH, stdin);

        add_entry(entries, num_entries, entries[num_entries].text);
        num_entries++;

        printf("Entry saved\n");
    }

    return 0;
}