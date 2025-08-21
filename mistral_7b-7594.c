//MISTRAL-7B DATASET v1.0 Category: Phone Book ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct {
    char name[50];
    char number[20];
} Contact;

void initPhoneBook(Contact phoneBook[], int size) {
    for (int i = 0; i < size; i++) {
        phoneBook[i].name[0] = '\0';
        phoneBook[i].number[0] = '\0';
    }
}

int findContactByName(Contact phoneBook[], char name[], int size) {
    for (int i = 0; i < size; i++) {
        if (strcmp(phoneBook[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

void addContact(Contact phoneBook[], char name[], char number[], int size) {
    int index = findContactByName(phoneBook, name, size);
    if (index != -1) {
        printf("Contact with this name already exists!\n");
        return;
    }

    int i = 0;
    for (; i < size; i++) {
        if (phoneBook[i].name[0] == '\0') {
            strcpy(phoneBook[i].name, name);
            strcpy(phoneBook[i].number, number);
            break;
        }
    }
}

void printPhoneBook(Contact phoneBook[], int size) {
    printf("\nPhone Book:\n");
    for (int i = 0; i < size; i++) {
        if (strlen(phoneBook[i].name) > 0 && strlen(phoneBook[i].number) > 0) {
            printf("%d. %s - %s\n", i + 1, phoneBook[i].name, phoneBook[i].number);
        }
    }
}

int main() {
    int size = 10;
    Contact phoneBook[size];
    initPhoneBook(phoneBook, size);

    char command[10];
    char name[50], number[20];

    while (1) {
        printf("\nPhoneBook Menu:\n1. Add Contact\n2. Print PhoneBook\n3. Exit\n");
        scanf("%s", command);

        if (strcmp(command, "1") == 0) {
            printf("Enter Name: ");
            scanf("%s", name);
            printf("Enter Number: ");
            scanf("%s", number);
            addContact(phoneBook, name, number, size);
        } else if (strcmp(command, "2") == 0) {
            printPhoneBook(phoneBook, size);
        } else if (strcmp(command, "3") == 0) {
            break;
        } else {
            printf("Invalid Command!\n");
        }
    }

    return 0;
}