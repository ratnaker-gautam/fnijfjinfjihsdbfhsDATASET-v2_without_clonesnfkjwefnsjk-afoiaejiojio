//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_ENTRIES 1000
#define MAX_ENTRY_LENGTH 1024

typedef struct {
    char date[11];
    char entry[MAX_ENTRY_LENGTH];
} entry_t;

entry_t entries[MAX_ENTRIES];
int num_entries = 0;

void add_entry(char* entry) {
    time_t now = time(NULL);
    strftime(entries[num_entries].date, sizeof(entries[num_entries].date), "%Y-%m-%d", localtime(&now));
    strncpy(entries[num_entries].entry, entry, MAX_ENTRY_LENGTH);
    num_entries++;
}

void print_entries() {
    for (int i = 0; i < num_entries; i++) {
        printf("%s: %s\n", entries[i].date, entries[i].entry);
    }
}

int search_entries(char* keyword) {
    for (int i = 0; i < num_entries; i++) {
        if (strstr(entries[i].entry, keyword)) {
            printf("%s: %s\n", entries[i].date, entries[i].entry);
            return 1;
        }
    }
    printf("No entries found.\n");
    return 0;
}

int main() {
    char entry[MAX_ENTRY_LENGTH];

    while (1) {
        printf("Enter an entry (or type 'quit' to exit):\n");
        fgets(entry, MAX_ENTRY_LENGTH, stdin);

        if (strcmp(entry, "quit") == 0) {
            break;
        }

        add_entry(entry);
    }

    while (1) {
        printf("Enter a keyword to search for (or type 'quit' to exit):\n");
        fgets(entry, MAX_ENTRY_LENGTH, stdin);

        if (strcmp(entry, "quit") == 0) {
            break;
        }

        search_entries(entry);
    }

    return 0;
}