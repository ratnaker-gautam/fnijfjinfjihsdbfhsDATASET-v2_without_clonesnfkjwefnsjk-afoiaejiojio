//Gemma-7B DATASET v1.0 Category: Phone Book ; Style: modular
#include <stdio.h>

// Define a structure to store phone book data
typedef struct phoneBook {
    char name[20];
    char number[20];
} phoneBook;

// Create an array of phone book entries
phoneBook phoneBookArray[100];

// Function to add a new entry to the phone book
void addEntry(phoneBook newEntry) {
    int i = 0;
    for (i = 0; i < 100; i++) {
        if (phoneBookArray[i].name[0] == '\0') {
            phoneBookArray[i] = newEntry;
            return;
        }
    }

    // If no empty slot is found, print an error message
    printf("Error: Phone book is full.\n");
}

// Function to search for a phone number
void searchNumber(char name[]) {
    int i = 0;
    for (i = 0; i < 100; i++) {
        if (strcmp(phoneBookArray[i].name, name) == 0) {
            printf("Phone number: %s\n", phoneBookArray[i].number);
            return;
        }
    }

    // If the name is not found, print an error message
    printf("Error: Name not found.\n");
}

int main() {
    // Create a new phone book entry
    phoneBook newEntry;
    newEntry.name[0] = '\0';
    newEntry.number[0] = '\0';

    // Add the new entry to the phone book
    addEntry(newEntry);

    // Search for the phone number of the new entry
    searchNumber("John Doe");

    return 0;
}