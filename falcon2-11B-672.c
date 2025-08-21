//Falcon2-11B DATASET v1.0 Category: Phone Book ; Style: accurate
#include <stdio.h>
#include <stdlib.h>

#define MAX_CONTACTS 100
#define MAX_NAME_LEN 20
#define MAX_PHONE_LEN 15

typedef struct {
    char name[MAX_NAME_LEN];
    char phone[MAX_PHONE_LEN];
} Contact;

Contact contacts[MAX_CONTACTS];
int numContacts = 0;

void addContact(const char* name, const char* phone) {
    if (numContacts >= MAX_CONTACTS) {
        printf("Phone book is full.\n");
        return;
    }
    strcpy(contacts[numContacts].name, name);
    strcpy(contacts[numContacts].phone, phone);
    numContacts++;
}

void displayAllContacts() {
    for (int i = 0; i < numContacts; i++) {
        printf("%s: %s\n", contacts[i].name, contacts[i].phone);
    }
}

void searchContact(const char* name) {
    for (int i = 0; i < numContacts; i++) {
        if (strcmp(contacts[i].name, name) == 0) {
            printf("%s: %s\n", contacts[i].name, contacts[i].phone);
            return;
        }
    }
    printf("Contact not found.\n");
}

int main() {
    addContact("John", "1234567890");
    addContact("Jane", "9876543210");
    displayAllContacts();

    searchContact("Jane");

    return 0;
}