//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LEN 100
#define MAX_EMAIL_LEN 100
#define MAX_SUBJECT_LEN 200
#define MAX_MESSAGE_LEN 1000

typedef struct {
    char name[MAX_NAME_LEN];
    char email[MAX_EMAIL_LEN];
} contact;

typedef struct {
    char subject[MAX_SUBJECT_LEN];
    char message[MAX_MESSAGE_LEN];
} email;

void add_contact(contact *contacts, int num_contacts, char *name, char *email) {
    int i;
    for (i = 0; i < num_contacts; i++) {
        if (strcmp(contacts[i].email, email) == 0) {
            strcpy(contacts[i].name, name);
            return;
        }
    }
    strcpy(contacts[num_contacts].name, name);
    strcpy(contacts[num_contacts].email, email);
    num_contacts++;
}

void send_email(contact *contacts, int num_contacts, char *subject, char *message) {
    int i;
    for (i = 0; i < num_contacts; i++) {
        printf("Sending email to %s (%s)\n", contacts[i].name, contacts[i].email);
    }
}

int main() {
    contact contacts[100];
    int num_contacts = 0;

    add_contact(contacts, num_contacts, "John Doe", "john.doe@example.com");
    add_contact(contacts, num_contacts, "Jane Doe", "jane.doe@example.com");

    send_email(contacts, num_contacts, "Test Email", "This is a test email!");

    return 0;
}