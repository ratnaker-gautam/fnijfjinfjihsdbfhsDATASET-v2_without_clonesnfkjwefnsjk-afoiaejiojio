//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 50
#define MAX_EMAIL_LENGTH 100
#define MAX_SUBJECT_LENGTH 200
#define MAX_MESSAGE_LENGTH 5000

typedef struct {
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAIL_LENGTH];
} Contact;

typedef struct {
    Contact recipient;
    char subject[MAX_SUBJECT_LENGTH];
    char message[MAX_MESSAGE_LENGTH];
} Email;

void add_contact(Contact* contacts, int num_contacts, char* name, char* email) {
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

void send_email(Email* email, int num_contacts, Contact* contacts) {
    int i;
    for (i = 0; i < num_contacts; i++) {
        if (strcmp(email->recipient.email, contacts[i].email) == 0) {
            printf("Sending email to %s (%s)\n", email->recipient.name, email->recipient.email);
            printf("Subject: %s\n", email->subject);
            printf("Message:\n%s", email->message);
        }
    }
}

void main() {
    int num_contacts = 0;
    Contact contacts[100];
    Email email;

    add_contact(contacts, num_contacts, "John Doe", "john.doe@example.com");
    add_contact(contacts, num_contacts, "Jane Doe", "jane.doe@example.com");

    strcpy(email.recipient.name, "John Doe");
    strcpy(email.recipient.email, "john.doe@example.com");
    strcpy(email.subject, "Test Email");
    strcpy(email.message, "Hello World!");

    send_email(&email, num_contacts, contacts);

    system("pause");
}