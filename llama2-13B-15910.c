//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define DIARY_MAX_ENTRIES 100
#define ENTRY_MAX_LENGTH 256

// Structure to store diary entries
typedef struct {
    char date[20];  // Date in the format "YYYY-MM-DD"
    char entry[ENTRY_MAX_LENGTH];  // Entry text
} diary_entry_t;

// Array to store diary entries
diary_entry_t diary[DIARY_MAX_ENTRIES];

// Function to add a new diary entry
void add_entry(char *date, char *entry) {
    int i;  // Iterator for finding a free slot in the array
    for (i = 0; i < DIARY_MAX_ENTRIES; i++) {
        if (diary[i].date[0] == '\0') {
            strcpy(diary[i].date, date);
            strcpy(diary[i].entry, entry);
            break;
        }
    }
    if (i == DIARY_MAX_ENTRIES) {
        printf("Error: Diary is full, cannot add new entry\n");
    }
}

// Function to display the diary entries
void display_entries() {
    int i;  // Iterator for iterating over the array
    for (i = 0; i < DIARY_MAX_ENTRIES; i++) {
        if (diary[i].date[0] != '\0') {
            printf("%s - %s\n", diary[i].date, diary[i].entry);
        }
    }
}

// Main function
int main() {
    char date[20];  // Current date
    char entry[ENTRY_MAX_LENGTH];  // Entry text

    // Get the current date
    getdate(date);

    // Add a new entry
    add_entry(date, entry);

    // Display the diary entries
    display_entries();

    return 0;
}

// Function to get the current date
void getdate(char *date) {
    time_t now;
    struct tm *current_time;

    time(&now);
    current_time = localtime(&now);
    strftime(date, sizeof(date), "%Y-%m-%d", current_time);
}