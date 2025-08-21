//Falcon-180B DATASET v1.0 Category: Phone Book ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the structure of a phone book entry
typedef struct {
    char name[50];
    char phone[20];
} PhoneBookEntry;

// Function to add a new entry to the phone book
void addEntry(PhoneBookEntry *book, int numEntries, char *name, char *phone) {
    if (numEntries >= 100) {
        printf("Phone book is full.\n");
        return;
    }
    strcpy(book[numEntries].name, name);
    strcpy(book[numEntries].phone, phone);
    numEntries++;
}

// Function to search for an entry in the phone book
int searchEntry(PhoneBookEntry *book, int numEntries, char *name) {
    for (int i = 0; i < numEntries; i++) {
        if (strcmp(book[i].name, name) == 0) {
            printf("Found entry for %s: %s\n", name, book[i].phone);
            return i;
        }
    }
    printf("Entry not found.\n");
    return -1;
}

// Function to delete an entry from the phone book
void deleteEntry(PhoneBookEntry *book, int numEntries, int index) {
    if (index >= 0 && index < numEntries) {
        printf("Deleted entry for %s.\n", book[index].name);
        for (int i = index; i < numEntries - 1; i++) {
            strcpy(book[i].name, book[i + 1].name);
            strcpy(book[i].phone, book[i + 1].phone);
        }
        numEntries--;
    } else {
        printf("Entry not found.\n");
    }
}

// Function to display the entire phone book
void displayPhoneBook(PhoneBookEntry *book, int numEntries) {
    printf("Phone Book:\n");
    for (int i = 0; i < numEntries; i++) {
        printf("%s: %s\n", book[i].name, book[i].phone);
    }
}

// Main function
int main() {
    PhoneBookEntry phoneBook[100];
    int numEntries = 0;

    // Example usage
    addEntry(phoneBook, numEntries, "John Doe", "555-1234");
    addEntry(phoneBook, numEntries, "Jane Doe", "555-5678");
    displayPhoneBook(phoneBook, numEntries);
    searchEntry(phoneBook, numEntries, "John Doe");
    deleteEntry(phoneBook, numEntries, 1);
    displayPhoneBook(phoneBook, numEntries);

    return 0;
}