//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAX_ENTRIES 10

// Structure to store diary entries
typedef struct {
    char date[10];
    char entry[50];
} diary_entry;

// Function to read and display diary entries
void read_diary() {
    // Open diary file in read mode
    FILE *diary = fopen("diary.txt", "r");

    // Check if file is empty
    if (diary == NULL) {
        printf("No diary entries found! Let's start by adding one today:\n");
        return;
    }

    // Read diary entries until end of file
    while (fgets(NULL, 0, diary) != NULL) {
        // Extract date and entry from line
        char date[10];
        char entry[50];
        sscanf(diary, "%s %s", date, entry);

        // Print current entry
        printf(" %s: %s\n", date, entry);
    }

    // Close diary file
    fclose(diary);
}

// Function to add a new diary entry
void add_entry() {
    // Prompt user for date and entry
    printf("What's your date? ");
    char date[10];
    fgets(date, 10, stdin);
    printf("What's your entry? ");
    char entry[50];
    fgets(entry, 50, stdin);

    // Add entry to diary file
    FILE *diary = fopen("diary.txt", "a");
    fprintf(diary, "%s %s\n", date, entry);
    fclose(diary);

    // Display updated diary entries
    read_diary();
}

int main() {
    // Display initial diary entries
    read_diary();

    // Ask user if they want to add a new entry
    printf("Do you want to add a new entry? (y/n): ");
    char response[2];
    fgets(response, 2, stdin);

    // Add new entry if user responds "y"
    if (response[0] == 'y') {
        add_entry();
    }

    return 0;
}