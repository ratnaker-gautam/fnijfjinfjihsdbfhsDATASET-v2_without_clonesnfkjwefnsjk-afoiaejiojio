//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_ENTRIES 100
#define MAX_ENTRY_LENGTH 500

typedef struct {
    char date[11];
    char entry[MAX_ENTRY_LENGTH];
} Entry;

Entry entries[MAX_ENTRIES];
int num_entries = 0;

void add_entry(char* date, char* entry) {
    strncpy(entries[num_entries].date, date, 11);
    strncpy(entries[num_entries].entry, entry, MAX_ENTRY_LENGTH);
    num_entries++;
}

void display_entries() {
    printf("Diary Entries:\n");
    for (int i = 0; i < num_entries; i++) {
        printf("%s - %s\n", entries[i].date, entries[i].entry);
    }
}

void search_entries(char* keyword) {
    int count = 0;
    for (int i = 0; i < num_entries; i++) {
        if (strstr(entries[i].entry, keyword)) {
            printf("%s - %s\n", entries[i].date, entries[i].entry);
            count++;
        }
    }
    if (count == 0) {
        printf("No entries found.\n");
    }
}

int main() {
    srand(time(NULL));

    add_entry("2022-01-01", "Happy New Year!");
    add_entry("2022-01-05", "Started a new job today.");
    add_entry("2022-01-10", "Went on a hike with friends.");

    display_entries();

    search_entries("job");

    return 0;
}