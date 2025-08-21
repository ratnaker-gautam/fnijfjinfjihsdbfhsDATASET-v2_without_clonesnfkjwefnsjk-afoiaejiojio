//GEMINI-pro DATASET v1.0 Category: Digital Diary ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Declare the diary structure
typedef struct diary {
    char date[11];
    char entry[1024];
} diary_t;

// Declare the diary array
diary_t diary[100];

// Declare the current entry index
int current_entry = 0;

// Function to add a new entry to the diary
void add_entry(char *date, char *entry) {
    // Copy the date and entry into the diary array
    strcpy(diary[current_entry].date, date);
    strcpy(diary[current_entry].entry, entry);

    // Increment the current entry index
    current_entry++;
}

// Function to print all the entries in the diary
void print_entries() {
    // Loop through the diary array and print each entry
    for (int i = 0; i < current_entry; i++) {
        printf("Date: %s\n", diary[i].date);
        printf("Entry: %s\n\n", diary[i].entry);
    }
}

// Function to search for an entry by date
void search_entry(char *date) {
    // Loop through the diary array and search for the entry
    for (int i = 0; i < current_entry; i++) {
        // If the date matches, print the entry
        if (strcmp(diary[i].date, date) == 0) {
            printf("Date: %s\n", diary[i].date);
            printf("Entry: %s\n\n", diary[i].entry);
            return;
        }
    }

    // If the date is not found, print an error message
    printf("No entry found for the given date.\n");
}

// Function to delete an entry by date
void delete_entry(char *date) {
    // Loop through the diary array and search for the entry
    for (int i = 0; i < current_entry; i++) {
        // If the date matches, delete the entry
        if (strcmp(diary[i].date, date) == 0) {
            // Shift the remaining entries down one
            for (int j = i; j < current_entry - 1; j++) {
                diary[j] = diary[j + 1];
            }

            // Decrement the current entry index
            current_entry--;

            // Print a success message
            printf("Entry deleted successfully.\n");
            return;
        }
    }

    // If the date is not found, print an error message
    printf("No entry found for the given date.\n");
}

// Main function
int main() {
    // Add some sample entries to the diary
    add_entry("2023-01-01", "Today I woke up feeling refreshed and excited for the new year. I can't wait to see what it brings.");
    add_entry("2023-01-02", "Today I went for a walk in the park. It was a beautiful day, and I enjoyed the fresh air and sunshine.");
    add_entry("2023-01-03", "Today I started working on a new project at work. I'm really excited about it, and I think it's going to be a lot of fun.");

    // Print all the entries in the diary
    printf("All entries:\n\n");
    print_entries();

    // Search for an entry by date
    printf("\n\nSearch for an entry by date:\n\n");
    search_entry("2023-01-02");

    // Delete an entry by date
    printf("\n\nDelete an entry by date:\n\n");
    delete_entry("2023-01-03");

    // Print the remaining entries in the diary
    printf("\n\nRemaining entries:\n\n");
    print_entries();

    return 0;
}