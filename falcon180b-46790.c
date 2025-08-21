//Falcon-180B DATASET v1.0 Category: Phone Book ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 100
#define MAX_NUMBER_LENGTH 20

// Define the structure for a phone book entry
typedef struct {
    char name[MAX_NAME_LENGTH];
    char number[MAX_NUMBER_LENGTH];
} PhoneBookEntry;

// Define the structure for the phone book itself
typedef struct {
    int numEntries;
    PhoneBookEntry entries[100];
} PhoneBook;

// Function to add an entry to the phone book
void addEntry(PhoneBook* pb, char* name, char* number) {
    // Check if there is space for a new entry
    if (pb->numEntries >= 100) {
        printf("Error: Phone book is full.\n");
        return;
    }

    // Add the new entry
    strcpy(pb->entries[pb->numEntries].name, name);
    strcpy(pb->entries[pb->numEntries].number, number);
    pb->numEntries++;
}

// Function to search for an entry in the phone book
PhoneBookEntry* searchEntry(PhoneBook* pb, char* name) {
    int i;

    // Search for the entry
    for (i = 0; i < pb->numEntries; i++) {
        if (strcmp(pb->entries[i].name, name) == 0) {
            // Entry found, return a pointer to it
            return &pb->entries[i];
        }
    }

    // Entry not found, return NULL
    return NULL;
}

// Function to display the phone book
void displayPhoneBook(PhoneBook* pb) {
    int i;

    // Display the entries
    for (i = 0; i < pb->numEntries; i++) {
        printf("%s: %s\n", pb->entries[i].name, pb->entries[i].number);
    }
}

// Main function to test the phone book
int main() {
    PhoneBook pb;
    pb.numEntries = 0;

    // Add some entries
    addEntry(&pb, "John Doe", "555-1234");
    addEntry(&pb, "Jane Doe", "555-5678");

    // Search for an entry
    PhoneBookEntry* entry = searchEntry(&pb, "John Doe");
    if (entry!= NULL) {
        printf("Found entry: %s - %s\n", entry->name, entry->number);
    } else {
        printf("Entry not found.\n");
    }

    // Display the phone book
    printf("Phone book:\n");
    displayPhoneBook(&pb);

    return 0;
}