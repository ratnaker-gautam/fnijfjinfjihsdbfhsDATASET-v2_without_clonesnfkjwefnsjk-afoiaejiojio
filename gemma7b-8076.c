//Gemma-7B DATASET v1.0 Category: Phone Book ; Style: lively
#include <stdio.h>
#include <string.h>

// Define the maximum number of entries in the phone book
#define MAX_ENTRIES 10

// Define the structure of a phone book entry
typedef struct PhoneBookEntry {
    char name[20];
    char number[20];
} PhoneBookEntry;

// Create an array of phone book entries
PhoneBookEntry phoneBook[MAX_ENTRIES];

// Function to add an entry to the phone book
void addEntry(char* name, char* number) {
    // Iterate over the phone book to find an empty slot
    for (int i = 0; i < MAX_ENTRIES; i++) {
        if (phoneBook[i].name[0] == '\0') {
            // Copy the name and number into the entry
            strcpy(phoneBook[i].name, name);
            strcpy(phoneBook[i].number, number);
            return;
        }
    }

    // If no empty slot is found, print an error message
    printf("Error: Phone book is full.\n");
}

// Function to search for an entry in the phone book
void searchEntry(char* name) {
    // Iterate over the phone book to find the entry
    for (int i = 0; i < MAX_ENTRIES; i++) {
        if (strcmp(phoneBook[i].name, name) == 0) {
            // Print the name and number of the entry
            printf("Name: %s\n", phoneBook[i].name);
            printf("Number: %s\n", phoneBook[i].number);
            return;
        }
    }

    // If the entry is not found, print an error message
    printf("Error: Entry not found.\n");
}

int main() {
    // Add some entries to the phone book
    addEntry("John Doe", "555-123-4567");
    addEntry("Jane Doe", "555-456-7890");
    addEntry("Peter Pan", "555-890-1234");

    // Search for an entry in the phone book
    searchEntry("John Doe");

    // Search for an entry that does not exist
    searchEntry("Mary Poppins");

    return 0;
}