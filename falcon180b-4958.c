//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LEN 100
#define MAX_EMAILS 10000

typedef struct {
    char name[MAX_NAME_LEN];
    char email[MAX_EMAILS][100];
    int num_emails;
} contact;

contact* create_contact(char* name) {
    contact* new_contact = (contact*)malloc(sizeof(contact));
    strcpy(new_contact->name, name);
    new_contact->num_emails = 0;
    return new_contact;
}

void add_email(contact* contact, char* email) {
    if (contact->num_emails >= MAX_EMAILS) {
        printf("Error: Contact '%s' has reached the maximum number of emails (%d).\n", contact->name, MAX_EMAILS);
        return;
    }
    strcpy(contact->email[contact->num_emails], email);
    contact->num_emails++;
}

void print_contact(contact* contact) {
    printf("Name: %s\n", contact->name);
    printf("Emails:\n");
    for (int i = 0; i < contact->num_emails; i++) {
        printf("\t%s\n", contact->email[i]);
    }
}

void free_contact(contact* contact) {
    free(contact);
}

contact* find_contact(contact* contacts, int num_contacts, char* name) {
    for (int i = 0; i < num_contacts; i++) {
        if (strcmp(contacts[i].name, name) == 0) {
            return &contacts[i];
        }
    }
    return NULL;
}

int main() {
    contact* contacts = (contact*)malloc(sizeof(contact) * 10);
    int num_contacts = 0;

    char input[100];
    while (1) {
        printf("Enter command (add/print/find/exit): ");
        scanf("%s", input);

        if (strcmp(input, "add") == 0) {
            printf("Enter name: ");
            scanf("%s", input);
            contact* new_contact = create_contact(input);
            contacts[num_contacts++] = *new_contact;
            free(new_contact);
        } else if (strcmp(input, "print") == 0) {
            if (num_contacts == 0) {
                printf("No contacts found.\n");
            } else {
                for (int i = 0; i < num_contacts; i++) {
                    print_contact(&contacts[i]);
                }
            }
        } else if (strcmp(input, "find") == 0) {
            printf("Enter name to find: ");
            scanf("%s", input);
            contact* found_contact = find_contact(contacts, num_contacts, input);
            if (found_contact!= NULL) {
                print_contact(found_contact);
            } else {
                printf("Contact not found.\n");
            }
        } else if (strcmp(input, "exit") == 0) {
            for (int i = 0; i < num_contacts; i++) {
                free_contact(&contacts[i]);
            }
            free(contacts);
            return 0;
        } else {
            printf("Invalid command.\n");
        }
    }

    return 0;
}