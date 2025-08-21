//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 1000
#define MAX_ENTRY_LENGTH 1000

// Struct to represent a diary entry
typedef struct {
    char date[20];
    char entry[MAX_ENTRY_LENGTH];
} DiaryEntry;

// Function to compare two diary entries by date
int compare_entries(const void *a, const void *b) {
    const DiaryEntry *entry_a = a;
    const DiaryEntry *entry_b = b;
    return strcmp(entry_a->date, entry_b->date);
}

// Function to display a diary entry
void display_entry(const DiaryEntry *entry) {
    printf("Date: %s\n", entry->date);
    printf("Entry: %s\n", entry->entry);
}

// Function to add a new diary entry
void add_entry(DiaryEntry *entries, int num_entries, char *date, char *entry) {
    strncpy(entries[num_entries].date, date, 20);
    strncpy(entries[num_entries].entry, entry, MAX_ENTRY_LENGTH);
    num_entries++;
}

// Function to search for a diary entry by date
int search_entry(DiaryEntry *entries, int num_entries, char *date) {
    qsort(entries, num_entries, sizeof(DiaryEntry), compare_entries);
    int i;
    for (i = 0; i < num_entries; i++) {
        if (strcmp(entries[i].date, date) == 0) {
            display_entry(&entries[i]);
            return 1;
        }
    }
    printf("Entry not found.\n");
    return 0;
}

int main() {
    DiaryEntry entries[MAX_ENTRIES];
    int num_entries = 0;

    // Add some sample entries
    add_entry(entries, num_entries, "2021-01-01", "New Year's Day");
    add_entry(entries, num_entries, "2021-01-02", "Started a new job");
    add_entry(entries, num_entries, "2021-01-05", "Had a great day");

    // Search for an entry
    char date[20];
    printf("Enter a date to search for: ");
    scanf("%s", date);
    search_entry(entries, num_entries, date);

    return 0;
}