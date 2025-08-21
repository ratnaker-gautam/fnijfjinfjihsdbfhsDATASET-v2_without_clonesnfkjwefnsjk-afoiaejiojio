//MISTRAL-7B DATASET v1.0 Category: Phone Book ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NAME_LEN 50
#define MAX_NUMBERS 100

typedef struct {
    char name[MAX_NAME_LEN];
    int number[MAX_NUMBERS];
    int num_numbers;
} Contact;

void toLowerCase(char *str) {
    int i = 0;
    while (str[i] != '\0') {
        if (isalpha(str[i]) && isupper(str[i])) {
            str[i] += 32;
        }
        i++;
    }
}

int searchName(Contact contacts[], char name[], int num_contacts) {
    for (int i = 0; i < num_contacts; i++) {
        toLowerCase(contacts[i].name);
        toLowerCase(name);
        if (strncmp(contacts[i].name, name, strlen(name)) == 0) {
            return i;
        }
    }
    return -1;
}

void addContact(Contact *contact, char name[], int number) {
    strcpy(contact->name, name);
    contact->number[contact->num_numbers] = number;
    contact->num_numbers++;
}

void printContact(Contact contact) {
    printf("%s: ", contact.name);
    for (int i = 0; i < contact.num_numbers; i++) {
        printf("%d ", contact.number[i]);
    }
    printf("\n");
}

int main() {
    Contact myContacts[10];
    char name[MAX_NAME_LEN];
    int choice, num, index;

    for (int i = 0; i < 10; i++) {
        myContacts[i].num_numbers = 0;
    }

    while (1) {
        printf("\nPhonebook\n1. Add contact\n2. Search contact\n3. Print all contacts\n4. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter name: ");
                scanf("%s", name);
                toLowerCase(name);
                printf("Enter number: ");
                scanf("%d", &num);
                index = searchName(myContacts, name, 10);
                if (index != -1) {
                    printf("Contact already exists.\n");
                } else {
                    addContact(&myContacts[index], name, num);
                    printf("Contact added successfully.\n");
                }
                break;
            case 2:
                printf("Enter name to search: ");
                scanf("%s", name);
                toLowerCase(name);
                index = searchName(myContacts, name, 10);
                if (index == -1) {
                    printf("Contact not found.\n");
                } else {
                    printContact(myContacts[index]);
                }
                break;
            case 3:
                for (int i = 0; i < 10; i++) {
                    if (myContacts[i].num_numbers > 0) {
                        printContact(myContacts[i]);
                    }
                }
                break;
            case 4:
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}