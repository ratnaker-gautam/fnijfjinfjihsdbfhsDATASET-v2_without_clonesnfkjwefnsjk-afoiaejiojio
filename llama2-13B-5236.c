//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_DIARY_ENTRIES 100
#define MAX_ENTRY_LENGTH 256

// Structure to store diary entries
typedef struct {
    char date[20];  // Date of the entry (YYYY-MM-DD)
    char entry[MAX_ENTRY_LENGTH];  // Entry text
} diary_entry_t;

// Array to store diary entries
diary_entry_t diary[MAX_DIARY_ENTRIES];

// Function to add a new diary entry
void add_entry(char *date, char *entry) {
    // Check if the date is valid
    if (strlen(date) != 10) {
        printf("Invalid date format\n");
        return;
    }

    // Check if the entry is not too long
    if (strlen(entry) > MAX_ENTRY_LENGTH) {
        printf("Entry is too long\n");
        return;
    }

    // Find the next available slot in the diary array
    int i = 0;
    while (i < MAX_DIARY_ENTRIES && diary[i].date[0] != '\0') {
        i++;
    }

    // If no available slot found, wrap around to the beginning of the array
    if (i == MAX_DIARY_ENTRIES) {
        i = 0;
    }

    // Copy the date and entry into the diary array
    strcpy(diary[i].date, date);
    strcpy(diary[i].entry, entry);

    // Print a message to the user
    printf("Diary entry added on %s\n", date);
}

// Function to display the diary entries
void display_diary() {
    int i = 0;
    printf("Diary Entries:\n");
    while (i < MAX_DIARY_ENTRIES) {
        printf("%4d. %s\n", i + 1, diary[i].entry);
        i++;
    }
}

int main() {
    // Initialize the diary array
    for (int i = 0; i < MAX_DIARY_ENTRIES; i++) {
        strcpy(diary[i].date, "");
        strcpy(diary[i].entry, "");
    }

    // Display the diary entries
    display_diary();

    // Add a new diary entry
    char date[] = "2023-03-14";
    char entry[] = "Went to the beach and had a great time!";
    add_entry(date, entry);

    // Display the updated diary entries
    display_diary();

    return 0;
}