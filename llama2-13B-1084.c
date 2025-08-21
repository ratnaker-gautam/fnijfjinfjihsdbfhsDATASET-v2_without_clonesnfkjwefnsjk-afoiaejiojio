//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NAME_LENGTH 256
#define MAX_PHONE_NUMBER_LENGTH 20

typedef struct {
    char name[MAX_NAME_LENGTH];
    char phoneNumber[MAX_PHONE_NUMBER_LENGTH];
} contact_t;

contact_t contacts[10];
int numContacts = 0;

void addContact(char *name, char *phoneNumber) {
    if (numContacts >= 10) {
        printf("Sorry, the phone book is full. Please delete some contacts first.\n");
        return;
    }
    strcpy(contacts[numContacts].name, name);
    strcpy(contacts[numContacts].phoneNumber, phoneNumber);
    numContacts++;
}

void printContacts() {
    printf("Contacts:\n");
    for (int i = 0; i < numContacts; i++) {
        printf("  %s: %s\n", contacts[i].name, contacts[i].phoneNumber);
    }
}

int main() {
    srand(time(NULL));

    // Add some random contacts
    for (int i = 0; i < 5; i++) {
        char name[MAX_NAME_LENGTH];
        char phoneNumber[MAX_PHONE_NUMBER_LENGTH];
        int num;
        do {
            num = rand() % 10 + 1;
            sprintf(name, "Person %d", num);
            sprintf(phoneNumber, "Phone number %d", num);
        } while (strcmp(name, contacts[0].name) && strcmp(phoneNumber, contacts[0].phoneNumber));
        addContact(name, phoneNumber);
    }

    // Print the contacts
    printContacts();

    return 0;
}