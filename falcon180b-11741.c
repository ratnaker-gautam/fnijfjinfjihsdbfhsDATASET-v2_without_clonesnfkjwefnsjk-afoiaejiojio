//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_ENTRIES 1000
#define MAX_ENTRY_LENGTH 1000

typedef struct {
    time_t timestamp;
    char entry[MAX_ENTRY_LENGTH];
} Entry;

Entry entries[MAX_ENTRIES];
int num_entries = 0;

void add_entry(char* input) {
    if (num_entries >= MAX_ENTRIES) {
        printf("Error: Maximum number of entries reached.\n");
        return;
    }

    time_t now = time(NULL);
    strftime(input, MAX_ENTRY_LENGTH, "%Y-%m-%d %H:%M:%S", localtime(&now));

    strcat(input, ": ");
    strcat(input, &input[10]);

    entries[num_entries++] = (Entry) {
       .timestamp = now,
       .entry = strdup(input)
    };
}

void view_entries() {
    if (num_entries == 0) {
        printf("No entries found.\n");
        return;
    }

    printf("Timestamp\tEntry\n");
    for (int i = 0; i < num_entries; i++) {
        printf("%ld\t%s\n", entries[i].timestamp, entries[i].entry);
    }
}

void search_entries(char* keyword) {
    if (num_entries == 0) {
        printf("No entries found.\n");
        return;
    }

    printf("Keyword search results:\n");
    for (int i = 0; i < num_entries; i++) {
        if (strstr(entries[i].entry, keyword)) {
            printf("%ld\t%s\n", entries[i].timestamp, entries[i].entry);
        }
    }
}

int main() {
    srand(time(NULL));

    char input[MAX_ENTRY_LENGTH];
    while (1) {
        printf("Enter your diary entry (up to %d characters):\n", MAX_ENTRY_LENGTH - 10);
        fgets(input, MAX_ENTRY_LENGTH, stdin);

        add_entry(input);
    }

    return 0;
}