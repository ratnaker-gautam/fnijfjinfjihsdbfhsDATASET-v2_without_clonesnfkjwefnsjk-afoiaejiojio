//MISTRAL-7B DATASET v1.0 Category: Phone Book ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 100
#define NAME_LENGTH 50
#define PHONE_LENGTH 15

struct knight {
    char name[NAME_LENGTH];
    char phone[PHONE_LENGTH];
};

struct knight phoneBook[MAX_ENTRIES];

int main() {
    int i, choice;
    char searchName[NAME_LENGTH];

    printf("Welcome to the Noble's Phonebook of Camelot!\n");

    for (i = 0; i < MAX_ENTRIES; i++) {
        strcpy(phoneBook[i].name, "Empty");
        strcpy(phoneBook[i].phone, "0000000000000");
    }

    do {
        printf("\nWhat would you like to do, noble knight?\n");
        printf("1. Add a new entry\n2. Search for an entry\n3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter a name, noble knight: ");
                scanf("%s", phoneBook[i].name);
                printf("Enter a phone number, noble knight: ");
                scanf("%s", phoneBook[i].phone);
                i++;
                break;

            case 2:
                printf("Enter a name to search, noble knight: ");
                scanf("%s", searchName);

                for (i = 0; i < MAX_ENTRIES; i++) {
                    if (strcmp(searchName, phoneBook[i].name) == 0) {
                        printf("Name found! Phone number: %s\n", phoneBook[i].phone);
                        goto nextMenu;
                    }
                }

                printf("Name not found.\n");
                break;

            case 3:
                printf("Farewell, noble knight!\n");
                break;

            default:
                printf("Invalid choice.\n");
        }

    nextMenu: {}

    } while (choice != 3);

    return 0;
}