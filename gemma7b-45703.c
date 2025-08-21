//Gemma-7B DATASET v1.0 Category: Phone Book ; Style: Alan Turing
// The C Phone Book

#include <stdio.h>
#include <string.h>

// Define the phone book structure
typedef struct PhoneBookEntry {
    char name[20];
    char number[20];
} PhoneBookEntry;

// Create an array of phone book entries
PhoneBookEntry phoneBook[100];

// Insert a phone book entry
void insertEntry(char name, char number) {
    int i = 0;
    for (i = 0; i < 100; i++) {
        if (phoneBook[i].name[0] == '\0') {
            strcpy(phoneBook[i].name, name);
            strcpy(phoneBook[i].number, number);
            return;
        }
    }

    // If no empty entry is found, print an error message
    printf("Error: Phone book is full.\n");
}

// Search for a phone book entry
void searchEntry(char name) {
    int i = 0;
    for (i = 0; i < 100; i++) {
        if (strcmp(phoneBook[i].name, name) == 0) {
            printf("Name: %s\n", phoneBook[i].name);
            printf("Number: %s\n", phoneBook[i].number);
            return;
        }
    }

    // If the entry is not found, print an error message
    printf("Error: Entry not found.\n");
}

int main() {
    // Insert some phone book entries
    insertEntry("John Doe", "123-456-7890");
    insertEntry("Jane Doe", "456-789-0123");
    insertEntry("Bob Smith", "321-456-7890");

    // Search for a phone book entry
    searchEntry("John Doe");

    // Search for an entry that does not exist
    searchEntry("Mary Smith");

    return 0;
}