//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 100
#define MAX_EMAIL_LENGTH 100
#define MAX_SUBJECT_LENGTH 100
#define MAX_MESSAGE_LENGTH 1000

typedef struct {
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAIL_LENGTH];
} contact;

typedef struct {
    contact recipient;
    char subject[MAX_SUBJECT_LENGTH];
    char message[MAX_MESSAGE_LENGTH];
} email;

void add_contact(contact* contacts, int num_contacts, char* name, char* email) {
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

void send_email(email* emails, int num_emails, char* subject, char* message) {
    int i;
    for (i = 0; i < num_emails; i++) {
        printf("Sending email to %s (%s)\nSubject: %s\nMessage:\n%s\n", emails[i].recipient.name, emails[i].recipient.email, subject, message);
    }
}

int main() {
    int num_contacts = 0;
    contact contacts[100]; // Maximum of 100 contacts
    int num_emails = 0;
    email emails[100]; // Maximum of 100 emails

    add_contact(contacts, num_contacts, "John Doe", "john.doe@example.com");
    add_contact(contacts, num_contacts, "Jane Doe", "jane.doe@example.com");

    emails[num_emails].recipient = contacts[0];
    strcpy(emails[num_emails].subject, "Test Email");
    strcpy(emails[num_emails].message, "Hello John, this is a test email.\n\nBest regards,\nThe Mailing List Manager");
    num_emails++;

    emails[num_emails].recipient = contacts[1];
    strcpy(emails[num_emails].subject, "Test Email");
    strcpy(emails[num_emails].message, "Hello Jane, this is a test email.\n\nBest regards,\nThe Mailing List Manager");
    num_emails++;

    send_email(emails, num_emails, "Test Email", "Hello, this is a test email.\n\nBest regards,\nThe Mailing List Manager");

    return 0;
}