//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EMAILS 1000
#define MAX_NAME_LENGTH 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAILS];
} Contact;

void add_contact(Contact* contacts, int num_contacts, char* name, char* email) {
    int i;
    for (i = 0; i < num_contacts; i++) {
        if (strcmp(contacts[i].name, name) == 0) {
            strcpy(contacts[i].email, email);
            return;
        }
    }
    strcpy(contacts[num_contacts].name, name);
    strcpy(contacts[num_contacts].email, email);
    num_contacts++;
}

void remove_contact(Contact* contacts, int num_contacts, char* name) {
    int i;
    for (i = 0; i < num_contacts; i++) {
        if (strcmp(contacts[i].name, name) == 0) {
            memmove(&contacts[i], &contacts[i+1], sizeof(Contact) * (num_contacts - i - 1));
            num_contacts--;
            return;
        }
    }
}

void send_email(Contact* contacts, int num_contacts, char* subject, char* message) {
    int i;
    printf("Sending email to %d contacts...\n", num_contacts);
    for (i = 0; i < num_contacts; i++) {
        printf("Sending email to %s (%s)\n", contacts[i].name, contacts[i].email);
    }
}

void main() {
    Contact contacts[MAX_EMAILS];
    int num_contacts = 0;

    add_contact(contacts, num_contacts, "John Doe", "john.doe@example.com");
    add_contact(contacts, num_contacts, "Jane Smith", "jane.smith@example.com");

    remove_contact(contacts, num_contacts, "John Doe");

    send_email(contacts, num_contacts, "Hello!", "This is a test email.");

    return 0;
}