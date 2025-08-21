//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ENTRIES 100
#define MAX_LENGTH 256

// Structure to store diary entries
typedef struct {
    char date[20];
    char entry[MAX_LENGTH];
} diary_entry;

// Function to print the current date
void print_date() {
    time_t now;
    struct tm *lt;

    now = time(NULL);
    lt = localtime(&now);

    printf("Today is: %d-%d-%d\n", lt->tm_mday, lt->tm_mon + 1, lt->tm_year + 1900);
}

// Function to add a new diary entry
void add_entry(diary_entry *entries, int *num_entries, const char *date, const char *entry) {
    int i;

    // Check if the current number of entries is equal to the maximum
    if (*num_entries == MAX_ENTRIES) {
        printf("Warning: Diary is full, skipping new entry\n");
        return;
    }

    // Find the next available slot in the array
    for (i = 0; i < *num_entries; i++) {
        if (strcmp(entries[i].date, date) == 0) {
            break;
        }
    }

    // If the date is not already present, add the entry
    if (i == *num_entries) {
        strcpy(entries[*num_entries].date, date);
        strcpy(entries[*num_entries].entry, entry);
        (*num_entries)++;
    }
}

// Function to display the diary entries
void display_entries(diary_entry *entries, int num_entries) {
    int i;

    printf("Diary Entries:\n");

    for (i = 0; i < num_entries; i++) {
        printf("%d-%d-%d: %s\n", entries[i].date[0], entries[i].date[1], entries[i].date[2], entries[i].entry);
    }
}

int main() {
    diary_entry entries[MAX_ENTRIES];
    int num_entries = 0;

    // Initialize the diary entries array
    for (int i = 0; i < MAX_ENTRIES; i++) {
        strcpy(entries[i].date, "");
        strcpy(entries[i].entry, "");
    }

    // Print the current date
    print_date();

    // Add new entries
    add_entry(entries, &num_entries, "01-01-2022", "Started new diary");
    add_entry(entries, &num_entries, "02-01-2022", "Went to the park");
    add_entry(entries, &num_entries, "03-01-2022", "Visited a museum");

    // Display the diary entries
    display_entries(entries, num_entries);

    return 0;
}