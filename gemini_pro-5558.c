//GEMINI-pro DATASET v1.0 Category: Digital Diary ; Style: rigorous
// C Digital Diary
// Input: User's diary entries and commands.
// Output: Stored diary entries and executed commands.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define maximum number of diary entries and maximum length of each entry.
#define MAX_ENTRIES 100
#define MAX_ENTRY_LENGTH 1000

// Define structure to represent a diary entry.
typedef struct {
    char date[11]; // Date of the entry (in "YYYY-MM-DD" format).
    char entry[MAX_ENTRY_LENGTH]; // Text of the entry.
} DiaryEntry;

// Create an array of diary entries.
DiaryEntry entries[MAX_ENTRIES];

// Initialize the number of diary entries to 0.
int num_entries = 0;

// Function to add a new diary entry.
void add_entry(char *date, char *entry) {
    // Check if there is space for a new entry.
    if (num_entries == MAX_ENTRIES) {
        printf("Error: Maximum number of diary entries reached.\n");
        return;
    }

    // Copy the date and entry into the array of entries.
    strcpy(entries[num_entries].date, date);
    strcpy(entries[num_entries].entry, entry);

    // Increment the number of diary entries.
    num_entries++;
}

// Function to print a diary entry.
void print_entry(int index) {
    // Check if the index is valid.
    if (index < 0 || index >= num_entries) {
        printf("Error: Invalid diary entry index.\n");
        return;
    }

    // Print the date and entry.
    printf("Date: %s\n", entries[index].date);
    printf("Entry: %s\n", entries[index].entry);
}

// Function to delete a diary entry.
void delete_entry(int index) {
    // Check if the index is valid.
    if (index < 0 || index >= num_entries) {
        printf("Error: Invalid diary entry index.\n");
        return;
    }

    // Shift the remaining entries down to fill the gap.
    for (int i = index; i < num_entries - 1; i++) {
        entries[i] = entries[i + 1];
    }

    // Decrement the number of diary entries.
    num_entries--;
}

// Function to search for a diary entry containing a given keyword.
void search_entry(char *keyword) {
    // Loop through all the diary entries.
    for (int i = 0; i < num_entries; i++) {
        // Check if the entry contains the keyword.
        if (strstr(entries[i].entry, keyword)) {
            // Print the entry.
            print_entry(i);
        }
    }
}

// Function to print all diary entries.
void print_all_entries() {
    // Loop through all the diary entries.
    for (int i = 0; i < num_entries; i++) {
        // Print the entry.
        print_entry(i);
    }
}

// Function to process user commands.
void process_command(char *command) {
    // Split the command into tokens.
    char *tokens[3];
    char *token = strtok(command, " ");
    for (int i = 0; i < 3; i++) {
        tokens[i] = token;
        token = strtok(NULL, " ");
    }

    // Check the first token to determine the command.
    if (strcmp(tokens[0], "add") == 0) {
        // Add a new diary entry.
        add_entry(tokens[1], tokens[2]);
    } else if (strcmp(tokens[0], "print") == 0) {
        // Print a diary entry.
        print_entry(atoi(tokens[1]));
    } else if (strcmp(tokens[0], "delete") == 0) {
        // Delete a diary entry.
        delete_entry(atoi(tokens[1]));
    } else if (strcmp(tokens[0], "search") == 0) {
        // Search for a diary entry containing a given keyword.
        search_entry(tokens[1]);
    } else if (strcmp(tokens[0], "all") == 0) {
        // Print all diary entries.
        print_all_entries();
    } else {
        // Print an error message.
        printf("Error: Invalid command.\n");
    }
}

// Main function to run the program.
int main() {
    // Read commands from the user until the user enters "quit".
    while (1) {
        char command[100];
        printf("> ");
        fgets(command, sizeof(command), stdin);
        if (strcmp(command, "quit\n") == 0) {
            break;
        }
        process_command(command);
    }

    return 0;
}