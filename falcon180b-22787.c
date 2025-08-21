//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: Dennis Ritchie
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_NAME_LEN 50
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

contact contacts[100];
email emails[100];

int num_contacts = 0;
int num_emails = 0;

void add_contact(char* name, char* email) {
    strcpy(contacts[num_contacts].name, name);
    strcpy(contacts[num_contacts].email, email);
    num_contacts++;
}

void send_email(char* subject, char* message) {
    email* e = &emails[num_emails];
    strcpy(e->subject, subject);
    strcpy(e->message, message);
    num_emails++;
}

void send_emails() {
    for (int i = 0; i < num_contacts; i++) {
        printf("Sending email to %s (%s)\n", contacts[i].name, contacts[i].email);
        send_email("Test Email", "Hello, World!");
    }
}

int main() {
    add_contact("John Doe", "johndoe@example.com");
    add_contact("Jane Doe", "janedoe@example.com");

    send_emails();

    return 0;
}