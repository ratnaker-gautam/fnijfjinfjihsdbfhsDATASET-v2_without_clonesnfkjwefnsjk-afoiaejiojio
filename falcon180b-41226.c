//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EMAILS 1000
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAILS][100];
    int num_emails;
} Contact;

void add_email(Contact* contact, char* email) {
    if (contact->num_emails >= MAX_EMAILS) {
        printf("Contact %s has too many emails.\n", contact->name);
        return;
    }
    strcpy(contact->email[contact->num_emails], email);
    contact->num_emails++;
}

int main() {
    Contact contacts[10];
    int num_contacts = 0;

    while (num_contacts < 10) {
        Contact* new_contact = &contacts[num_contacts];
        printf("Enter name for contact %d: ", num_contacts + 1);
        scanf("%s", new_contact->name);

        while (1) {
            printf("Enter email for %s (or leave blank to finish): ", new_contact->name);
            char email[100];
            scanf("%s", email);

            if (strcmp(email, "") == 0) {
                break;
            }

            add_email(new_contact, email);
        }

        num_contacts++;
    }

    printf("Mailing list:\n");
    for (int i = 0; i < num_contacts; i++) {
        printf("Name: %s\n", contacts[i].name);
        for (int j = 0; j < contacts[i].num_emails; j++) {
            printf("Email: %s\n", contacts[i].email[j]);
        }
    }

    return 0;
}