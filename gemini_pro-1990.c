//GEMINI-pro DATASET v1.0 Category: Phone Book ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 50
#define MAX_NUMBER_LENGTH 20
#define MAX_PHONE_BOOK_SIZE 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    char number[MAX_NUMBER_LENGTH];
} PhoneBookEntry;

PhoneBookEntry phoneBook[MAX_PHONE_BOOK_SIZE];
int phoneBookSize = 0;

void addEntry(char *name, char *number) {
    if (phoneBookSize >= MAX_PHONE_BOOK_SIZE) {
        printf("Phone book is full!\n");
        return;
    }

    strcpy(phoneBook[phoneBookSize].name, name);
    strcpy(phoneBook[phoneBookSize].number, number);
    phoneBookSize++;
}

void removeEntry(char *name) {
    int i;
    for (i = 0; i < phoneBookSize; i++) {
        if (strcmp(phoneBook[i].name, name) == 0) {
            break;
        }
    }

    if (i == phoneBookSize) {
        printf("Entry not found!\n");
        return;
    }

    for (; i < phoneBookSize - 1; i++) {
        phoneBook[i] = phoneBook[i + 1];
    }

    phoneBookSize--;
}

void printPhoneBook() {
    int i;
    for (i = 0; i < phoneBookSize; i++) {
        printf("%s: %s\n", phoneBook[i].name, phoneBook[i].number);
    }
}

int main() {
    addEntry("Alice", "1234567890");
    addEntry("Bob", "0987654321");
    addEntry("Charlie", "1122334455");
    addEntry("Dave", "6677889900");
    addEntry("Eve", "5566778899");

    printPhoneBook();

    removeEntry("Charlie");

    printPhoneBook();

    return 0;
}