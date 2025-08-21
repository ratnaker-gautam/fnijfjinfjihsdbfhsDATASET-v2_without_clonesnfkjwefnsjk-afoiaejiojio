//Falcon2-11B DATASET v1.0 Category: Phone Book ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct contact {
    char name[50];
    char phone[20];
};

void add_contact(struct contact *contacts, int num_contacts, char *name, char *phone) {
    struct contact new_contact;
    strcpy(new_contact.name, name);
    strcpy(new_contact.phone, phone);

    if (num_contacts >= sizeof(contacts) / sizeof(struct contact)) {
        printf("Phone book is full!\n");
        return;
    }

    contacts[num_contacts] = new_contact;
    num_contacts++;
}

void search_contact(struct contact *contacts, int num_contacts, char *name) {
    int i;
    for (i = 0; i < num_contacts; i++) {
        if (strcmp(contacts[i].name, name) == 0) {
            printf("Name: %s\nPhone: %s\n", contacts[i].name, contacts[i].phone);
            return;
        }
    }

    printf("Contact not found!\n");
}

void display_contacts(struct contact *contacts, int num_contacts) {
    int i;
    for (i = 0; i < num_contacts; i++) {
        printf("Name: %s\nPhone: %s\n", contacts[i].name, contacts[i].phone);
    }
}

int main() {
    struct contact contacts[100];
    int num_contacts = 0;

    printf("Welcome to the Phone Book!\n");

    while (1) {
        char option;
        printf("1. Add a contact\n2. Search a contact\n3. Display all contacts\n4. Exit\n");
        scanf("%c", &option);

        switch (option) {
            case '1':
                char name[50];
                char phone[20];
                printf("Enter name: ");
                scanf("%s", name);
                printf("Enter phone: ");
                scanf("%s", phone);
                add_contact(contacts, num_contacts, name, phone);
                break;
            case '2':
                char search_name[50];
                printf("Enter name to search: ");
                scanf("%s", search_name);
                search_contact(contacts, num_contacts, search_name);
                break;
            case '3':
                display_contacts(contacts, num_contacts);
                break;
            case '4':
                printf("Goodbye!\n");
                return 0;
            default:
                printf("Invalid option!\n");
        }
    }
}