//Falcon2-11B DATASET v1.0 Category: Phone Book ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

struct PhoneBook {
    char name[50];
    char phoneNumber[20];
};

void insertPhoneBook(struct PhoneBook* phoneBook, char* name, char* phoneNumber) {
    if (phoneBook == NULL) {
        return;
    }

    strcpy(phoneBook->name, name);
    strcpy(phoneBook->phoneNumber, phoneNumber);
}

void searchPhoneBook(struct PhoneBook* phoneBook, char* name) {
    if (phoneBook == NULL) {
        return;
    }

    if (strcmp(phoneBook->name, name) == 0) {
        printf("Phone Number: %s\n", phoneBook->phoneNumber);
    }
}

void deletePhoneBook(struct PhoneBook* phoneBook, char* name) {
    if (phoneBook == NULL) {
        return;
    }

    if (strcmp(phoneBook->name, name) == 0) {
        free(phoneBook);
    }
}

int main() {
    struct PhoneBook* phoneBook = NULL;

    insertPhoneBook(phoneBook, "John Doe", "1234567890");
    insertPhoneBook(phoneBook, "Jane Doe", "0987654321");

    searchPhoneBook(phoneBook, "John Doe");
    searchPhoneBook(phoneBook, "Jane Doe");

    deletePhoneBook(phoneBook, "Jane Doe");

    searchPhoneBook(phoneBook, "Jane Doe");

    return 0;
}