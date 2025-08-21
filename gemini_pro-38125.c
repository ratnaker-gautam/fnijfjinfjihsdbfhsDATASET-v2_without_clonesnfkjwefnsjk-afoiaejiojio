//GEMINI-pro DATASET v1.0 Category: Digital Diary ; Style: systematic
// Digital Diary C Program
// Author: Your Name

#include <stdio.h>
#include <stdlib.h>

// Max number of diary entries
#define MAX_ENTRIES 100

// Entry structure
typedef struct entry {
    char title[50];  // Entry title
    char content[500]; // Entry content
} entry;

// Function to add a new entry
int add_entry(entry entries[], int num_entries) {
    if (num_entries >= MAX_ENTRIES) {
        printf("Diary is full!\n");
        return -1;
    }

    // Get user input
    printf("Title: ");
    gets(entries[num_entries].title);
    printf("Content: ");
    gets(entries[num_entries].content);

    // Increment number of entries
    num_entries++;

    return 0;
}

// Function to edit an entry
int edit_entry(entry entries[], int num_entries) {
    // Get user input
    printf("Entry number to edit: ");
    int entry_num;
    scanf("%d", &entry_num);

    if (entry_num < 1 || entry_num > num_entries) {
        printf("Invalid entry number!\n");
        return -1;
    }

    // Get updated input
    entry_num--;
    printf("New title: ");
    gets(entries[entry_num].title);
    printf("New content: ");
    gets(entries[entry_num].content);

    return 0;
}

// Function to delete an entry
int delete_entry(entry entries[], int num_entries) {
    // Get user input
    printf("Entry number to delete: ");
    int entry_num;
    scanf("%d", &entry_num);

    if (entry_num < 1 || entry_num > num_entries) {
        printf("Invalid entry number!\n");
        return -1;
    }

    // Shift entries down
    entry_num--;
    for (int i = entry_num; i < num_entries - 1; i++) {
        entries[i] = entries[i + 1];
    }

    // Decrement number of entries
    num_entries--;

    return 0;
}

// Function to view all entries
void view_entries(entry entries[], int num_entries) {
    if (num_entries == 0) {
        printf("Diary is empty!\n");
        return;
    }

    for (int i = 0; i < num_entries; i++) {
        printf("Entry %d:\n", i + 1);
        printf("Title: %s\n", entries[i].title);
        printf("Content: %s\n\n", entries[i].content);
    }
}

// Main function
int main() {
    // Declare diary entries array
    entry entries[MAX_ENTRIES];

    // Initialize number of entries to 0
    int num_entries = 0;

    // Main loop
    while (1) {
        // Display menu
        printf("1. Add Entry\n");
        printf("2. Edit Entry\n");
        printf("3. Delete Entry\n");
        printf("4. View Entries\n");
        printf("5. Quit\n");
        printf("Enter your choice: ");

        // Get user choice
        int choice;
        scanf("%d", &choice);

        // Handle user choice
        switch (choice) {
            case 1:
                add_entry(entries, num_entries);
                num_entries++;
                break;
            case 2:
                edit_entry(entries, num_entries);
                break;
            case 3:
                delete_entry(entries, num_entries);
                num_entries--;
                break;
            case 4:
                view_entries(entries, num_entries);
                break;
            case 5:
                printf("Quitting...\n");
                exit(0);
            default:
                printf("Invalid choice!\n");
        }
    }

    return 0;
}