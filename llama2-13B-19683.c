//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: safe
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define DIARY_MAX_ENTRIES 10
#define ENTRY_LENGTH 256

// Structure to store diary entries
typedef struct {
    char date[20];
    char entry[ENTRY_LENGTH];
} diary_entry_t;

// Array to store diary entries
diary_entry_t diary[DIARY_MAX_ENTRIES];

// Function to add a new diary entry
void add_entry(char *date, char *entry) {
    int i;

    // Find the first empty slot in the array
    for (i = 0; i < DIARY_MAX_ENTRIES; i++) {
        if (diary[i].date[0] == '\0') {
            break;
        }
    }

    // If no empty slots found, wrap around to the beginning of the array
    if (i == DIARY_MAX_ENTRIES) {
        i = 0;
    }

    // Copy the date and entry into the array
    strcpy(diary[i].date, date);
    strcpy(diary[i].entry, entry);
}

// Function to display the diary entries
void display_entries() {
    int i;

    // Print the date and entry for each entry in the array
    for (i = 0; i < DIARY_MAX_ENTRIES; i++) {
        printf("%s - %s\n", diary[i].date, diary[i].entry);
    }
}

// Function to check if a diary entry exists for a given date
int check_entry(char *date) {
    int i;

    // Check each entry in the array for the given date
    for (i = 0; i < DIARY_MAX_ENTRIES; i++) {
        if (strcmp(diary[i].date, date) == 0) {
            return 1; // Entry found
        }
    }

    return 0; // Entry not found
}

int main() {
    // Initialize the diary array with empty entries
    for (int i = 0; i < DIARY_MAX_ENTRIES; i++) {
        strcpy(diary[i].date, "");
        strcpy(diary[i].entry, "");
    }

    // Add some diary entries
    add_entry("2023-03-01", "Went to the park");
    add_entry("2023-03-02", "Visited a museum");
    add_entry("2023-03-03", "Had a picnic");

    // Display the diary entries
    display_entries();

    // Check if an entry exists for a given date
    if (check_entry("2023-03-04")) {
        printf("Entry found for March 4th\n");
    } else {
        printf("No entry found for March 4th\n");
    }

    return 0;
}