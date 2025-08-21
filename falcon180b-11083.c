//Falcon-180B DATASET v1.0 Category: Phone Book ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 1000
#define MAX_NAME 30
#define MAX_NUMBER 20

// Define the structure of a phone book entry
typedef struct {
    char name[MAX_NAME];
    char number[MAX_NUMBER];
} PhoneBookEntry;

// Define the structure of a phone book
typedef struct {
    int numEntries;
    PhoneBookEntry entries[MAX_ENTRIES];
} PhoneBook;

// Function to initialize a phone book
void initPhoneBook(PhoneBook* pb) {
    pb->numEntries = 0;
}

// Function to add an entry to the phone book
void addEntry(PhoneBook* pb, char* name, char* number) {
    if (pb->numEntries >= MAX_ENTRIES) {
        printf("Error: Phone book is full.\n");
        return;
    }

    strcpy(pb->entries[pb->numEntries].name, name);
    strcpy(pb->entries[pb->numEntries].number, number);

    pb->numEntries++;
}

// Function to search for an entry in the phone book
int searchEntry(PhoneBook* pb, char* name) {
    for (int i = 0; i < pb->numEntries; i++) {
        if (strcmp(pb->entries[i].name, name) == 0) {
            printf("Found entry: %s - %s\n", pb->entries[i].name, pb->entries[i].number);
            return 1;
        }
    }

    printf("Entry not found.\n");
    return 0;
}

// Function to print all entries in the phone book
void printEntries(PhoneBook* pb) {
    for (int i = 0; i < pb->numEntries; i++) {
        printf("%s - %s\n", pb->entries[i].name, pb->entries[i].number);
    }
}

int main() {
    // Initialize a phone book
    PhoneBook pb;
    initPhoneBook(&pb);

    // Add some entries
    addEntry(&pb, "John Doe", "555-1234");
    addEntry(&pb, "Jane Doe", "555-5678");

    // Search for an entry
    searchEntry(&pb, "John Doe");

    // Print all entries
    printEntries(&pb);

    return 0;
}