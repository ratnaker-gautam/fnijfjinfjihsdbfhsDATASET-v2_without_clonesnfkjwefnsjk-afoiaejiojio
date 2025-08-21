//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define a struct to store diary entries
typedef struct {
    char date[20];  // Date (YYYY-MM-DD)
    char entry[100]; // Entry text
} diary_entry_t;

// Define an array to store diary entries
diary_entry_t diary[10];

// Function to add a new diary entry
void add_entry(char *date, char *entry) {
    int i;
    for (i = 0; i < 10; i++) {
        if (strcmp(diary[i].date, date) == 0) {
            strcpy(diary[i].entry, entry);
            break;
        }
    }
    if (i == 10) {
        printf("Error: Diary is full, cannot add new entry.\n");
    }
}

// Function to display all diary entries
void display_entries() {
    int i;
    for (i = 0; i < 10; i++) {
        printf("%s - %s\n", diary[i].date, diary[i].entry);
    }
}

// Function to search for a specific diary entry
int search_entry(char *date, char *entry) {
    int i;
    for (i = 0; i < 10; i++) {
        if (strcmp(diary[i].date, date) == 0 && strcmp(diary[i].entry, entry) == 0) {
            return i;
        }
    }
    return -1;
}

// Main program
int main() {
    // Add diary entries
    add_entry("2022-01-01", "New Year's Day");
    add_entry("2022-01-15", "First snowfall");
    add_entry("2022-02-14", "Valentine's Day");
    add_entry("2022-03-17", "St. Patrick's Day");
    add_entry("2022-04-01", "April Fool's Day");
    add_entry("2022-05-05", "Cinco de Mayo");

    // Display all diary entries
    display_entries();

    // Search for a specific diary entry
    int found = search_entry("2022-01-15", "First snowfall");
    if (found != -1) {
        printf("Found entry: %s\n", diary[found].entry);
    } else {
        printf("No entry found.\n");
    }

    return 0;
}