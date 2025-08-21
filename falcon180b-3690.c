//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NAME_LENGTH 64

typedef struct {
    char name[MAX_NAME_LENGTH];
    char email[MAX_NAME_LENGTH];
} contact;

typedef struct {
    contact *contacts;
    int num_contacts;
    int max_contacts;
} mailing_list;

void init_mailing_list(mailing_list *ml) {
    ml->contacts = NULL;
    ml->num_contacts = 0;
    ml->max_contacts = 0;
}

void add_contact(mailing_list *ml, char *name, char *email) {
    contact *new_contact = malloc(sizeof(contact));
    strcpy(new_contact->name, name);
    strcpy(new_contact->email, email);
    ml->contacts = realloc(ml->contacts, sizeof(contact) * (ml->num_contacts + 1));
    ml->contacts[ml->num_contacts] = *new_contact;
    ml->num_contacts++;
}

void print_contacts(mailing_list *ml) {
    for (int i = 0; i < ml->num_contacts; i++) {
        printf("Name: %s\nEmail: %s\n", ml->contacts[i].name, ml->contacts[i].email);
    }
}

int main() {
    mailing_list ml;
    init_mailing_list(&ml);

    char choice;
    do {
        printf("\nMailing List Manager\n");
        printf("1. Add Contact\n2. Print Contacts\n3. Exit\n");
        scanf("%c", &choice);

        switch (choice) {
            case '1':
                char name[MAX_NAME_LENGTH];
                char email[MAX_NAME_LENGTH];
                printf("Enter name: ");
                scanf("%s", name);
                printf("Enter email: ");
                scanf("%s", email);
                add_contact(&ml, name, email);
                break;
            case '2':
                print_contacts(&ml);
                break;
            case '3':
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice!\n");
        }
    } while (choice!= '3');

    return 0;
}