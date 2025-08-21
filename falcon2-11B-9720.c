//Falcon2-11B DATASET v1.0 Category: Phone Book ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Struct to represent a phone book entry
typedef struct {
    char name[50];
    char number[15];
} PhoneBookEntry;

// Function to add a new phone book entry
void addEntry(PhoneBookEntry *phoneBook, const char *name, const char *number) {
    int index = 0;
    while (phoneBook[index].name[0]!= '\0') {
        index++;
    }
    strcpy(phoneBook[index].name, name);
    strcpy(phoneBook[index].number, number);
}

// Function to search for an entry in the phone book
int searchEntry(PhoneBookEntry *phoneBook, const char *name) {
    int index = 0;
    while (phoneBook[index].name[0]!= '\0') {
        if (strcmp(phoneBook[index].name, name) == 0) {
            return 1;
        }
        index++;
    }
    return 0;
}

// Function to display all entries in the phone book
void displayEntries(PhoneBookEntry *phoneBook) {
    for (int i = 0; phoneBook[i].name[0]!= '\0'; i++) {
        printf("Name: %s, Number: %s\n", phoneBook[i].name, phoneBook[i].number);
    }
}

// Function to remove an entry from the phone book
void removeEntry(PhoneBookEntry *phoneBook, const char *name) {
    int index = 0;
    while (phoneBook[index].name[0]!= '\0') {
        if (strcmp(phoneBook[index].name, name) == 0) {
            for (int j = index; j < sizeof(phoneBook) / sizeof(PhoneBookEntry); j++) {
                phoneBook[j - 1] = phoneBook[j];
            }
            phoneBook[sizeof(phoneBook) / sizeof(PhoneBookEntry) - 1].name[0] = '\0';
            phoneBook[sizeof(phoneBook) / sizeof(PhoneBookEntry) - 1].number[0] = '\0';
            return;
        }
        index++;
    }
    printf("Entry not found!\n");
}

int main() {
    PhoneBookEntry phoneBook[100];
    char name[50];
    char number[15];

    // Add some entries to the phone book
    addEntry(phoneBook, "John Doe", "1234567890");
    addEntry(phoneBook, "Jane Smith", "0987654321");
    addEntry(phoneBook, "Mike Johnson", "5555555555");

    // Search for an entry in the phone book
    printf("Enter the name to search for: ");
    scanf("%s", name);
    if (searchEntry(phoneBook, name) == 1) {
        printf("Entry found!\n");
    } else {
        printf("Entry not found!\n");
    }

    // Display all entries in the phone book
    printf("Phone Book Entries:\n");
    displayEntries(phoneBook);

    // Remove an entry from the phone book
    printf("Enter the name to remove: ");
    scanf("%s", name);
    removeEntry(phoneBook, name);

    // Display all entries in the phone book again
    printf("Updated Phone Book Entries:\n");
    displayEntries(phoneBook);

    return 0;
}