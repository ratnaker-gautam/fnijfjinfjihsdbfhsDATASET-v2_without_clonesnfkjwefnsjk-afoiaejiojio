//Falcon-180B DATASET v1.0 Category: Phone Book ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 1000

struct phonebook {
    char name[50];
    char number[20];
};

void addContact(struct phonebook *book, int index, char *name, char *number) {
    strcpy(book[index].name, name);
    strcpy(book[index].number, number);
}

void deleteContact(struct phonebook *book, int index) {
    book[index].name[0] = '\0';
    book[index].number[0] = '\0';
}

void searchContact(struct phonebook *book, char *name) {
    int i;
    for (i = 0; i < MAX; i++) {
        if (book[i].name[0]!= '\0' && strcmp(book[i].name, name) == 0) {
            printf("Name: %s\nNumber: %s\n", book[i].name, book[i].number);
            return;
        }
    }
    printf("Contact not found.\n");
}

int main() {
    struct phonebook book[MAX];
    int choice, index;

    for (index = 0; index < MAX; index++) {
        book[index].name[0] = '\0';
        book[index].number[0] = '\0';
    }

    do {
        printf("\nPhonebook Menu:\n");
        printf("1. Add contact\n2. Delete contact\n3. Search contact\n4. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter name: ");
                scanf("%s", book[0].name);
                printf("Enter number: ");
                scanf("%s", book[0].number);
                addContact(book, 0, book[0].name, book[0].number);
                break;
            case 2:
                printf("Enter contact index: ");
                scanf("%d", &index);
                deleteContact(book, index);
                break;
            case 3:
                printf("Enter name to search: ");
                scanf("%s", book[0].name);
                searchContact(book, book[0].name);
                break;
            case 4:
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    } while (choice!= 4);

    return 0;
}