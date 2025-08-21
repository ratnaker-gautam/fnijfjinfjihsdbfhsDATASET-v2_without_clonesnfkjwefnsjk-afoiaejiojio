//Code Llama-13B DATASET v1.0 Category: Phone Book ; Style: Ada Lovelace
/*
 * Phone Book in Ada Lovelace style
 *
 * This program allows users to add, delete, and search for phone numbers in a phone book.
 * The phone book is stored in a file and can be accessed by multiple users.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LEN 30
#define MAX_NUM_LEN 15
#define MAX_PHONE_BOOK_SIZE 100

typedef struct {
    char name[MAX_NAME_LEN];
    char number[MAX_NUM_LEN];
} PhoneBookEntry;

int addEntry(PhoneBookEntry* phoneBook, int size, char* name, char* number) {
    if (size >= MAX_PHONE_BOOK_SIZE) {
        printf("Phone book is full.\n");
        return -1;
    }

    strcpy(phoneBook[size].name, name);
    strcpy(phoneBook[size].number, number);

    return size + 1;
}

int deleteEntry(PhoneBookEntry* phoneBook, int size, char* name) {
    int i;

    for (i = 0; i < size; i++) {
        if (strcmp(phoneBook[i].name, name) == 0) {
            break;
        }
    }

    if (i == size) {
        printf("Entry not found.\n");
        return -1;
    }

    for (; i < size - 1; i++) {
        phoneBook[i] = phoneBook[i + 1];
    }

    return size - 1;
}

void searchEntry(PhoneBookEntry* phoneBook, int size, char* name) {
    int i;

    for (i = 0; i < size; i++) {
        if (strcmp(phoneBook[i].name, name) == 0) {
            printf("%s: %s\n", phoneBook[i].name, phoneBook[i].number);
            return;
        }
    }

    printf("Entry not found.\n");
}

int main() {
    PhoneBookEntry phoneBook[MAX_PHONE_BOOK_SIZE];
    int size = 0;
    char command[100];

    while (1) {
        printf("> ");
        fgets(command, 100, stdin);

        if (strcmp(command, "add") == 0) {
            char name[MAX_NAME_LEN];
            char number[MAX_NUM_LEN];

            printf("Enter name: ");
            fgets(name, MAX_NAME_LEN, stdin);
            printf("Enter number: ");
            fgets(number, MAX_NUM_LEN, stdin);

            size = addEntry(phoneBook, size, name, number);
        } else if (strcmp(command, "delete") == 0) {
            char name[MAX_NAME_LEN];

            printf("Enter name: ");
            fgets(name, MAX_NAME_LEN, stdin);

            size = deleteEntry(phoneBook, size, name);
        } else if (strcmp(command, "search") == 0) {
            char name[MAX_NAME_LEN];

            printf("Enter name: ");
            fgets(name, MAX_NAME_LEN, stdin);

            searchEntry(phoneBook, size, name);
        } else if (strcmp(command, "exit") == 0) {
            break;
        } else {
            printf("Invalid command.\n");
        }
    }

    return 0;
}