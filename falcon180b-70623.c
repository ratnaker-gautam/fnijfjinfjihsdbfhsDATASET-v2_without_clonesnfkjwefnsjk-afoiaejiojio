//Falcon-180B DATASET v1.0 Category: Phone Book ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the structure for a phone book entry
typedef struct {
    char name[50];
    char phone[15];
} PhoneBookEntry;

// Function to add a new entry to the phone book
void addEntry(PhoneBookEntry *phoneBook, int size, int *numEntries, char name[], char phone[]) {
    if (*numEntries == size) {
        printf("Phone book is full.\n");
        return;
    }
    strcpy(phoneBook[*numEntries].name, name);
    strcpy(phoneBook[*numEntries].phone, phone);
    (*numEntries)++;
}

// Function to search for an entry in the phone book
int searchEntry(PhoneBookEntry *phoneBook, int size, int numEntries, char name[]) {
    for (int i = 0; i < numEntries; i++) {
        if (strcmp(phoneBook[i].name, name) == 0) {
            return i;
        }
    }
    return -1; // Entry not found
}

// Function to display all entries in the phone book
void displayEntries(PhoneBookEntry *phoneBook, int size, int numEntries) {
    printf("Phone book entries:\n");
    for (int i = 0; i < numEntries; i++) {
        printf("%s: %s\n", phoneBook[i].name, phoneBook[i].phone);
    }
}

int main() {
    PhoneBookEntry phoneBook[100]; // Initialize the phone book with 100 entries
    int numEntries = 0; // Keep track of the number of entries

    // Add some entries to the phone book
    addEntry(phoneBook, 100, &numEntries, "John Smith", "555-1234");
    addEntry(phoneBook, 100, &numEntries, "Jane Doe", "555-5678");
    addEntry(phoneBook, 100, &numEntries, "Bob Johnson", "555-9012");

    // Display all entries in the phone book
    displayEntries(phoneBook, 100, numEntries);

    // Search for an entry in the phone book
    int index = searchEntry(phoneBook, 100, numEntries, "Jane Doe");
    if (index!= -1) {
        printf("Found entry for %s at index %d\n", "Jane Doe", index);
    } else {
        printf("Entry not found.\n");
    }

    return 0;
}