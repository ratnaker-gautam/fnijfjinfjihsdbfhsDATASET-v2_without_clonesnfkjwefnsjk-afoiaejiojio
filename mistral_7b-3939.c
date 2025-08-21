//MISTRAL-7B DATASET v1.0 Category: Phone Book ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_CONTACTS 100

typedef struct {
    char name[50];
    char phone[20];
    char address[100];
} Contact;

typedef struct {
    Contact contacts[MAX_CONTACTS];
    int num_contacts;
} PhoneBook;

void initPhoneBook(PhoneBook *pb) {
    pb->num_contacts = 0;
}

bool addContact(PhoneBook *pb, const char *name, const char *phone, const char *address) {
    if (pb->num_contacts < MAX_CONTACTS) {
        strcpy(pb->contacts[pb->num_contacts].name, name);
        strcpy(pb->contacts[pb->num_contacts].phone, phone);
        strcpy(pb->contacts[pb->num_contacts].address, address);
        pb->num_contacts++;
        return true;
    } else {
        return false;
    }
}

Contact *findContactByName(PhoneBook *pb, const char *name) {
    for (int i = 0; i < pb->num_contacts; i++) {
        if (strcmp(pb->contacts[i].name, name) == 0) {
            return &pb->contacts[i];
        }
    }
    return NULL;
}

void printContact(const Contact *c) {
    printf("Name: %s\n", c->name);
    printf("Phone: %s\n", c->phone);
    printf("Address: %s\n", c->address);
}

void printPhoneBook(const PhoneBook *pb) {
    printf("Phone Book:\n");
    for (int i = 0; i < pb->num_contacts; i++) {
        printContact(&pb->contacts[i]);
        printf("\n");
    }
}

int main() {
    PhoneBook phoneBook;
    initPhoneBook(&phoneBook);

    addContact(&phoneBook, "John Doe", "555-1234", "123 Main St.");
    addContact(&phoneBook, "Jane Smith", "555-5678", "456 Elm St.");
    addContact(&phoneBook, "Bob Johnson", "555-9876", "789 Oak St.");

    printPhoneBook(&phoneBook);

    Contact *contact = findContactByName(&phoneBook, "Jane Smith");
    if (contact != NULL) {
        printContact(contact);
    }

    return 0;
}