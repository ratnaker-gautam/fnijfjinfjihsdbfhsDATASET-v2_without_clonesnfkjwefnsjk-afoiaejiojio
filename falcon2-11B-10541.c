//Falcon2-11B DATASET v1.0 Category: Phone Book ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to represent a phone book entry
typedef struct {
    char name[100];
    char number[20];
} PhoneBookEntry;

// Structure to represent the phone book
typedef struct {
    int size;
    PhoneBookEntry* entries;
} PhoneBook;

// Function to add a new entry to the phone book
void addEntry(PhoneBook* phoneBook, char* name, char* number) {
    if (phoneBook->size >= phoneBook->entries) {
        printf("Phone book is full\n");
        return;
    }
    strcpy(phoneBook->entries[phoneBook->size].name, name);
    strcpy(phoneBook->entries[phoneBook->size].number, number);
    phoneBook->size++;
}

// Function to remove an entry from the phone book
void removeEntry(PhoneBook* phoneBook, char* name) {
    int index = -1;
    for (int i = 0; i < phoneBook->size; i++) {
        if (strcmp(phoneBook->entries[i].name, name) == 0) {
            index = i;
            break;
        }
    }
    if (index!= -1) {
        for (int i = index; i < phoneBook->size - 1; i++) {
            phoneBook->entries[i] = phoneBook->entries[i + 1];
        }
        phoneBook->size--;
    }
}

// Function to display the phone book
void displayBook(PhoneBook* phoneBook) {
    printf("Phone Book:\n");
    for (int i = 0; i < phoneBook->size; i++) {
        printf("%s : %s\n", phoneBook->entries[i].name, phoneBook->entries[i].number);
    }
}

int main() {
    PhoneBook phoneBook;
    phoneBook.size = 0;
    phoneBook.entries = NULL;

    // Add entries to the phone book
    addEntry(&phoneBook, "John", "1234567890");
    addEntry(&phoneBook, "Jane", "9876543210");
    addEntry(&phoneBook, "Bob", "5555555555");

    // Display the phone book
    displayBook(&phoneBook);

    // Remove an entry from the phone book
    removeEntry(&phoneBook, "Bob");

    // Display the phone book again
    displayBook(&phoneBook);

    return 0;
}