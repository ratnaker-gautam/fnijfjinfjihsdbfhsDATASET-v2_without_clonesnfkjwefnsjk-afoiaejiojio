//GEMINI-pro DATASET v1.0 Category: Phone Book ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct contact {
    char name[50];
    char number[50];
} contact;

contact phoneBook[100];
int numContacts = 0;

void addContact(char *name, char *number) {
    strcpy(phoneBook[numContacts].name, name);
    strcpy(phoneBook[numContacts].number, number);
    numContacts++;
}

void printContact(contact *contact) {
    printf("Name: %s\n", contact->name);
    printf("Number: %s\n\n", contact->number);
}

void printAllContacts() {
    for (int i = 0; i < numContacts; i++) {
        printContact(&phoneBook[i]);
    }
}

void searchContact(char *name) {
    for (int i = 0; i < numContacts; i++) {
        if (strcmp(phoneBook[i].name, name) == 0) {
            printContact(&phoneBook[i]);
            return;
        }
    }
    printf("Contact not found\n");
}

void deleteContact(char *name) {
    for (int i = 0; i < numContacts; i++) {
        if (strcmp(phoneBook[i].name, name) == 0) {
            for (int j = i + 1; j < numContacts; j++) {
                phoneBook[j - 1] = phoneBook[j];
            }
            numContacts--;
            printf("Contact deleted\n");
            return;
        }
    }
    printf("Contact not found\n");
}

int main() {
    addContact("Ada Lovelace", "123-456-7890");
    addContact("Charles Babbage", "234-567-8901");
    addContact("Grace Hopper", "345-678-9012");
    addContact("Alan Turing", "456-789-0123");
    addContact("John von Neumann", "567-890-1234");

    printAllContacts();

    searchContact("Ada Lovelace");
    searchContact("Nikola Tesla");

    deleteContact("Grace Hopper");

    printAllContacts();

    return 0;
}