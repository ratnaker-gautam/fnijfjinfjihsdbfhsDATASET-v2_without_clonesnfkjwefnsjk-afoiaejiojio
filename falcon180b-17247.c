//Falcon-180B DATASET v1.0 Category: Phone Book ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CONTACTS 100

typedef struct contact {
    char name[50];
    char phone[15];
} Contact;

void add_contact(Contact *contacts, int num_contacts, char *name, char *phone) {
    if (num_contacts >= MAX_CONTACTS) {
        printf("Phone book is full.\n");
        return;
    }
    strcpy(contacts[num_contacts].name, name);
    strcpy(contacts[num_contacts].phone, phone);
    num_contacts++;
}

void search_contact(Contact *contacts, int num_contacts, char *name) {
    for (int i = 0; i < num_contacts; i++) {
        if (strcmp(contacts[i].name, name) == 0) {
            printf("Name: %s\nPhone: %s\n", contacts[i].name, contacts[i].phone);
            return;
        }
    }
    printf("Contact not found.\n");
}

void delete_contact(Contact *contacts, int num_contacts, char *name) {
    for (int i = 0; i < num_contacts; i++) {
        if (strcmp(contacts[i].name, name) == 0) {
            for (int j = i; j < num_contacts - 1; j++) {
                strcpy(contacts[j].name, contacts[j+1].name);
                strcpy(contacts[j].phone, contacts[j+1].phone);
            }
            num_contacts--;
            return;
        }
    }
    printf("Contact not found.\n");
}

int main() {
    Contact contacts[MAX_CONTACTS];
    int num_contacts = 0;

    add_contact(contacts, num_contacts, "John Doe", "123-456-7890");
    add_contact(contacts, num_contacts, "Jane Doe", "987-654-3210");

    search_contact(contacts, num_contacts, "John Doe");
    delete_contact(contacts, num_contacts, "John Doe");

    return 0;
}