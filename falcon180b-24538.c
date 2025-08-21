//Falcon-180B DATASET v1.0 Category: Phone Book ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 1000

// Define the structure for a phone book entry
typedef struct {
    char name[50];
    char phone[15];
} PhoneBook;

// Define the structure for the phone book
typedef struct {
    int numEntries;
    PhoneBook entries[MAX];
} PhoneBookDB;

// Function to add a new entry to the phone book
void addEntry(PhoneBookDB *db, char *name, char *phone) {
    // Check if there is space for a new entry
    if (db->numEntries >= MAX) {
        printf("Phone book is full!\n");
        return;
    }

    // Add the new entry to the phone book
    strcpy(db->entries[db->numEntries].name, name);
    strcpy(db->entries[db->numEntries].phone, phone);
    db->numEntries++;

    printf("Entry added successfully!\n");
}

// Function to search for an entry in the phone book
int searchEntry(PhoneBookDB *db, char *name) {
    // Search for the entry in the phone book
    for (int i = 0; i < db->numEntries; i++) {
        if (strcmp(db->entries[i].name, name) == 0) {
            // Entry found
            printf("Name: %s\nPhone: %s\n", db->entries[i].name, db->entries[i].phone);
            return 1;
        }
    }

    // Entry not found
    printf("Entry not found.\n");
    return 0;
}

// Function to print the entire phone book
void printPhoneBook(PhoneBookDB *db) {
    // Print the phone book
    printf("Phone Book:\n");
    for (int i = 0; i < db->numEntries; i++) {
        printf("Name: %s\nPhone: %s\n", db->entries[i].name, db->entries[i].phone);
    }
}

int main() {
    // Initialize the phone book
    PhoneBookDB phoneBook;
    phoneBook.numEntries = 0;

    // Add some entries to the phone book
    addEntry(&phoneBook, "John Doe", "123-456-7890");
    addEntry(&phoneBook, "Jane Doe", "987-654-3210");

    // Print the phone book
    printPhoneBook(&phoneBook);

    // Search for an entry
    char name[50];
    printf("Enter a name to search for: ");
    scanf("%s", name);
    searchEntry(&phoneBook, name);

    return 0;
}