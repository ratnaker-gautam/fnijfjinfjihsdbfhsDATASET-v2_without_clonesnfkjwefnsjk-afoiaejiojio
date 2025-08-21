//Falcon2-11B DATASET v1.0 Category: Phone Book ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 50
#define MAX_CONTACTS 100

typedef struct Contact {
    char name[MAX_NAME_LENGTH];
    char number[20];
} Contact;

typedef struct PhoneBook {
    Contact contacts[MAX_CONTACTS];
    int numContacts;
} PhoneBook;

PhoneBook createPhoneBook() {
    PhoneBook phoneBook;
    phoneBook.numContacts = 0;
    return phoneBook;
}

void addContact(PhoneBook* phoneBook, const char* name, const char* number) {
    if (phoneBook->numContacts >= MAX_CONTACTS) {
        fprintf(stderr, "Phone book is full. Cannot add more contacts.\n");
        return;
    }

    Contact newContact;
    strcpy(newContact.name, name);
    strcpy(newContact.number, number);

    phoneBook->contacts[phoneBook->numContacts] = newContact;
    phoneBook->numContacts++;
}

void searchContact(PhoneBook* phoneBook, const char* name) {
    for (int i = 0; i < phoneBook->numContacts; i++) {
        if (strcmp(phoneBook->contacts[i].name, name) == 0) {
            printf("Name: %s\nNumber: %s\n", phoneBook->contacts[i].name, phoneBook->contacts[i].number);
            break;
        }
    }
}

void deleteContact(PhoneBook* phoneBook, const char* name) {
    for (int i = 0; i < phoneBook->numContacts; i++) {
        if (strcmp(phoneBook->contacts[i].name, name) == 0) {
            strcpy(phoneBook->contacts[i].name, "");
            strcpy(phoneBook->contacts[i].number, "");
            phoneBook->numContacts--;
            break;
        }
    }
}

int main() {
    PhoneBook phoneBook = createPhoneBook();

    addContact(&phoneBook, "John", "1234567890");
    addContact(&phoneBook, "Jane", "0987654321");

    searchContact(&phoneBook, "John");
    searchContact(&phoneBook, "Jane");
    searchContact(&phoneBook, "Mike");

    deleteContact(&phoneBook, "Jane");

    searchContact(&phoneBook, "John");
    searchContact(&phoneBook, "Jane");
    searchContact(&phoneBook, "Mike");

    return 0;
}