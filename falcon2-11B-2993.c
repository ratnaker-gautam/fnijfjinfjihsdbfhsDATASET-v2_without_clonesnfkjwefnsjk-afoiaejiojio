//Falcon2-11B DATASET v1.0 Category: Phone Book ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct PhoneBook {
    char name[50];
    char number[20];
};

struct PhoneBook* createPhoneBook() {
    struct PhoneBook* phoneBook = (struct PhoneBook*)malloc(sizeof(struct PhoneBook));
    if (phoneBook == NULL) {
        printf("Memory allocation failed.\n");
        return NULL;
    }
    memset(phoneBook, 0, sizeof(struct PhoneBook));
    return phoneBook;
}

void destroyPhoneBook(struct PhoneBook* phoneBook) {
    if (phoneBook == NULL) {
        return;
    }
    free(phoneBook);
}

void addEntry(struct PhoneBook* phoneBook, const char* name, const char* number) {
    if (phoneBook == NULL) {
        printf("Phone book is empty.\n");
        return;
    }
    if (strlen(name) >= sizeof(phoneBook->name) || strlen(number) >= sizeof(phoneBook->number)) {
        printf("Name and number too long.\n");
        return;
    }
    memset(phoneBook->name, 0, sizeof(phoneBook->name));
    memset(phoneBook->number, 0, sizeof(phoneBook->number));
    strcpy(phoneBook->name, name);
    strcpy(phoneBook->number, number);
}

void removeEntry(struct PhoneBook* phoneBook, const char* name) {
    if (phoneBook == NULL) {
        printf("Phone book is empty.\n");
        return;
    }
    if (strlen(name) >= sizeof(phoneBook->name)) {
        printf("Name too long.\n");
        return;
    }
    memset(phoneBook->name, 0, sizeof(phoneBook->name));
    strcpy(phoneBook->name, name);
}

void searchEntry(struct PhoneBook* phoneBook, const char* name) {
    if (phoneBook == NULL) {
        printf("Phone book is empty.\n");
        return;
    }
    if (strlen(name) >= sizeof(phoneBook->name)) {
        printf("Name too long.\n");
        return;
    }
    if (strcmp(phoneBook->name, name) == 0) {
        printf("Found entry: %s\n", phoneBook->name);
    } else {
        printf("Entry not found.\n");
    }
}

int main() {
    struct PhoneBook* phoneBook = createPhoneBook();
    if (phoneBook == NULL) {
        return 1;
    }
    addEntry(phoneBook, "Alice", "1234567890");
    addEntry(phoneBook, "Bob", "9876543210");
    removeEntry(phoneBook, "Alice");
    searchEntry(phoneBook, "Bob");
    destroyPhoneBook(phoneBook);
    return 0;
}