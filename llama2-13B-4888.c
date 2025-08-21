//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NAME_LENGTH 256
#define MAX_PHONE_NUMBER_LENGTH 32

typedef struct {
    char name[MAX_NAME_LENGTH];
    char phoneNumber[MAX_PHONE_NUMBER_LENGTH];
} contact_t;

contact_t contacts[10];
int numContacts = 0;

void addContact(char *name, char *phoneNumber) {
    if (numContacts >= 10) {
        printf("Sorry, the phone book is full! Please delete some entries before adding more.\n");
        return;
    }

    strcpy(contacts[numContacts].name, name);
    strcpy(contacts[numContacts].phoneNumber, phoneNumber);
    numContacts++;
}

void printContacts() {
    printf("Phone Book:\n");
    for (int i = 0; i < numContacts; i++) {
        printf("Name: %s, Phone Number: %s\n", contacts[i].name, contacts[i].phoneNumber);
    }
}

int main() {
    srand(time(NULL));

    // Add some random contacts
    for (int i = 0; i < 5; i++) {
        char name[MAX_NAME_LENGTH];
        char phoneNumber[MAX_PHONE_NUMBER_LENGTH];
        int length = rand() % (MAX_NAME_LENGTH - 1) + 1;
        for (int j = 0; j < length; j++) {
            name[j] = 'a' + rand() % 26;
        }
        name[length] = '\0';
        length = rand() % (MAX_PHONE_NUMBER_LENGTH - 1) + 1;
        for (int j = 0; j < length; j++) {
            phoneNumber[j] = '0' + rand() % 10;
        }
        phoneNumber[length] = '\0';
        addContact(name, phoneNumber);
    }

    printContacts();

    return 0;
}