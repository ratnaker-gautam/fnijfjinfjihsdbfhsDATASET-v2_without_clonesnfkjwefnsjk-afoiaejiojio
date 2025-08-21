//GEMINI-pro DATASET v1.0 Category: Phone Book ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of entries in the phone book
#define MAX_ENTRIES 100

// Define the structure of a phone book entry
typedef struct {
    char name[50];
    char number[20];
} PhoneBookEntry;

// Define the phone book as an array of entries
PhoneBookEntry phoneBook[MAX_ENTRIES];

// Declare the functions used in the program
void addEntry(char *name, char *number);
void deleteEntry(char *name);
void findEntry(char *name);
void listEntries();
void saveEntries();
void loadEntries();

// The main function of the program
int main() {
    // Load the phone book from a file
    loadEntries();

    // Print a welcome message
    printf("Welcome to the Turing Phone Book!\n");

    // Get the user's choice
    int choice;
    do {
        printf("1. Add an entry\n");
        printf("2. Delete an entry\n");
        printf("3. Find an entry\n");
        printf("4. List all entries\n");
        printf("5. Save the phone book\n");
        printf("6. Quit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        // Perform the user's choice
        switch (choice) {
            case 1:
                // Get the name and number of the new entry
                char name[50];
                char number[20];
                printf("Enter the name: ");
                scanf("%s", name);
                printf("Enter the number: ");
                scanf("%s", number);

                // Add the new entry to the phone book
                addEntry(name, number);
                break;
            case 2:
                // Get the name of the entry to delete
                char nameToDelete[50];
                printf("Enter the name of the entry to delete: ");
                scanf("%s", nameToDelete);

                // Delete the entry from the phone book
                deleteEntry(nameToDelete);
                break;
            case 3:
                // Get the name of the entry to find
                char nameToFind[50];
                printf("Enter the name of the entry to find: ");
                scanf("%s", nameToFind);

                // Find the entry in the phone book
                findEntry(nameToFind);
                break;
            case 4:
                // List all the entries in the phone book
                listEntries();
                break;
            case 5:
                // Save the phone book to a file
                saveEntries();
                break;
            case 6:
                // Quit the program
                break;
            default:
                // Print an error message
                printf("Invalid choice\n");
        }
    } while (choice != 6);

    return 0;
}

// Add an entry to the phone book
void addEntry(char *name, char *number) {
    // Find the first empty entry in the phone book
    int i;
    for (i = 0; i < MAX_ENTRIES; i++) {
        if (phoneBook[i].name[0] == '\0') {
            break;
        }
    }

    // If there is no empty entry, print an error message
    if (i == MAX_ENTRIES) {
        printf("Phone book is full\n");
        return;
    }

    // Copy the name and number to the new entry
    strcpy(phoneBook[i].name, name);
    strcpy(phoneBook[i].number, number);
}

// Delete an entry from the phone book
void deleteEntry(char *name) {
    // Find the entry to delete
    int i;
    for (i = 0; i < MAX_ENTRIES; i++) {
        if (strcmp(phoneBook[i].name, name) == 0) {
            break;
        }
    }

    // If the entry was not found, print an error message
    if (i == MAX_ENTRIES) {
        printf("Entry not found\n");
        return;
    }

    // Delete the entry
    phoneBook[i].name[0] = '\0';
    phoneBook[i].number[0] = '\0';
}

// Find an entry in the phone book
void findEntry(char *name) {
    // Find the entry
    int i;
    for (i = 0; i < MAX_ENTRIES; i++) {
        if (strcmp(phoneBook[i].name, name) == 0) {
            break;
        }
    }

    // If the entry was not found, print an error message
    if (i == MAX_ENTRIES) {
        printf("Entry not found\n");
        return;
    }

    // Print the entry
    printf("%s: %s\n", phoneBook[i].name, phoneBook[i].number);
}

// List all the entries in the phone book
void listEntries() {
    // Print each entry in the phone book
    int i;
    for (i = 0; i < MAX_ENTRIES; i++) {
        if (phoneBook[i].name[0] != '\0') {
            printf("%s: %s\n", phoneBook[i].name, phoneBook[i].number);
        }
    }
}

// Save the phone book to a file
void saveEntries() {
    // Open the file
    FILE *file = fopen("phoneBook.txt", "w");

    // Write the entries to the file
    int i;
    for (i = 0; i < MAX_ENTRIES; i++) {
        if (phoneBook[i].name[0] != '\0') {
            fprintf(file, "%s: %s\n", phoneBook[i].name, phoneBook[i].number);
        }
    }

    // Close the file
    fclose(file);
}

// Load the phone book from a file
void loadEntries() {
    // Open the file
    FILE *file = fopen("phoneBook.txt", "r");

    // Read the entries from the file
    int i;
    for (i = 0; i < MAX_ENTRIES; i++) {
        if (fscanf(file, "%s: %s", phoneBook[i].name, phoneBook[i].number) != 2) {
            break;
        }
    }

    // Close the file
    fclose(file);
}