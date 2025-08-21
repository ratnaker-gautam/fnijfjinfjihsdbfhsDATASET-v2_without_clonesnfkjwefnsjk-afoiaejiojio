//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 50
#define MAX_EMAIL_LENGTH 100
#define MAX_SUBJECTS 20
#define MAX_MESSAGE_LENGTH 500

typedef struct {
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAIL_LENGTH];
} Contact;

typedef struct {
    char subject[MAX_SUBJECTS];
    char message[MAX_MESSAGE_LENGTH];
    int num_contacts;
    Contact *contacts;
} MailingList;

void create_contact(Contact *contact) {
    printf("Enter name: ");
    scanf("%s", contact->name);
    printf("Enter email: ");
    scanf("%s", contact->email);
}

void display_contact(Contact contact) {
    printf("Name: %s\nEmail: %s\n", contact.name, contact.email);
}

void create_mailing_list(MailingList *mailing_list) {
    mailing_list->num_contacts = 0;
    mailing_list->contacts = NULL;
}

void add_contact(MailingList *mailing_list, Contact contact) {
    mailing_list->contacts = realloc(mailing_list->contacts, sizeof(Contact) * (mailing_list->num_contacts + 1));
    mailing_list->contacts[mailing_list->num_contacts] = contact;
    mailing_list->num_contacts++;
}

void display_mailing_list(MailingList mailing_list) {
    for (int i = 0; i < mailing_list.num_contacts; i++) {
        display_contact(mailing_list.contacts[i]);
    }
}

int main() {
    MailingList mailing_list;
    create_mailing_list(&mailing_list);

    int choice;
    do {
        printf("\n1. Add contact\n2. Display mailing list\n3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                Contact contact;
                create_contact(&contact);
                add_contact(&mailing_list, contact);
                break;
            case 2:
                display_mailing_list(mailing_list);
                break;
            case 3:
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    } while (choice!= 3);

    return 0;
}