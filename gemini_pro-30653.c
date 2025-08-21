//GEMINI-pro DATASET v1.0 Category: Phone Book ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum size of a name and phone number
#define MAX_NAME_SIZE 50
#define MAX_PHONE_SIZE 20

// Define the structure of a phone book entry
typedef struct {
    char name[MAX_NAME_SIZE]; // The name of the person
    char phone[MAX_PHONE_SIZE]; // The phone number of the person
} PhoneBookEntry;

// Define the size of the phone book
#define PHONE_BOOK_SIZE 100

// Create the phone book
PhoneBookEntry phoneBook[PHONE_BOOK_SIZE];

// Get the size of the phone book
int getPhoneBookSize() {
    // Return the size of the phone book
    return PHONE_BOOK_SIZE;
}

// Get a phone book entry by name
PhoneBookEntry* getPhoneBookEntryByName(char *name) {
    // Loop through the phone book
    for (int i = 0; i < getPhoneBookSize(); i++) {
        // If the name matches, return the entry
        if (strcmp(phoneBook[i].name, name) == 0) {
            return &phoneBook[i];
        }
    }

    // If the name was not found, return NULL
    return NULL;
}

// Get a phone book entry by phone number
PhoneBookEntry* getPhoneBookEntryByPhone(char *phone) {
    // Loop through the phone book
    for (int i = 0; i < getPhoneBookSize(); i++) {
        // If the phone number matches, return the entry
        if (strcmp(phoneBook[i].phone, phone) == 0) {
            return &phoneBook[i];
        }
    }

    // If the phone number was not found, return NULL
    return NULL;
}

// Add a phone book entry
void addPhoneBookEntry(char *name, char *phone) {
    // Find the first empty entry in the phone book
    for (int i = 0; i < getPhoneBookSize(); i++) {
        if (phoneBook[i].name[0] == '\0') {
            // Copy the name and phone number into the entry
            strcpy(phoneBook[i].name, name);
            strcpy(phoneBook[i].phone, phone);

            // Break out of the loop
            break;
        }
    }
}

// Delete a phone book entry by name
void deletePhoneBookEntryByName(char *name) {
    // Find the entry in the phone book
    PhoneBookEntry *entry = getPhoneBookEntryByName(name);

    // If the entry was not found, return
    if (entry == NULL) {
        return;
    }

    // Clear the entry
    memset(entry, 0, sizeof(PhoneBookEntry));
}

// Delete a phone book entry by phone number
void deletePhoneBookEntryByPhone(char *phone) {
    // Find the entry in the phone book
    PhoneBookEntry *entry = getPhoneBookEntryByPhone(phone);

    // If the entry was not found, return
    if (entry == NULL) {
        return;
    }

    // Clear the entry
    memset(entry, 0, sizeof(PhoneBookEntry));
}

// Print the phone book
void printPhoneBook() {
    // Loop through the phone book
    for (int i = 0; i < getPhoneBookSize(); i++) {
        // If the entry is not empty, print it
        if (phoneBook[i].name[0] != '\0') {
            printf("%s: %s\n", phoneBook[i].name, phoneBook[i].phone);
        }
    }
}

// Main function
int main() {
    // Add some entries to the phone book
    addPhoneBookEntry("John Doe", "555-1212");
    addPhoneBookEntry("Jane Doe", "555-1213");
    addPhoneBookEntry("John Smith", "555-1214");

    // Print the phone book
    printPhoneBook();

    // Get a phone book entry by name
    PhoneBookEntry *entry = getPhoneBookEntryByName("John Doe");

    // If the entry was found, print it
    if (entry != NULL) {
        printf("Found entry: %s: %s\n", entry->name, entry->phone);
    } else {
        printf("Entry not found.\n");
    }

    // Delete a phone book entry by name
    deletePhoneBookEntryByName("John Smith");

    // Print the phone book again
    printPhoneBook();

    return 0;
}