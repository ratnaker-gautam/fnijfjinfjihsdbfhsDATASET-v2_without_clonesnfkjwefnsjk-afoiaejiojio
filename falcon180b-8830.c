//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 100
#define MAX_EMAIL_LENGTH 100
#define MAX_SUBJECT_LENGTH 200
#define MAX_BODY_LENGTH 1000

typedef struct {
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAIL_LENGTH];
} contact;

typedef struct {
    char subject[MAX_SUBJECT_LENGTH];
    char body[MAX_BODY_LENGTH];
} message;

contact contacts[100];
int num_contacts = 0;

void add_contact(char* name, char* email) {
    strncpy(contacts[num_contacts].name, name, MAX_NAME_LENGTH);
    strncpy(contacts[num_contacts].email, email, MAX_EMAIL_LENGTH);
    num_contacts++;
}

void send_message(char* subject, char* body) {
    message msg;
    strncpy(msg.subject, subject, MAX_SUBJECT_LENGTH);
    strncpy(msg.body, body, MAX_BODY_LENGTH);

    for (int i = 0; i < num_contacts; i++) {
        sprintf(msg.body + strlen(msg.body), "\n\nSent to %s (%s)", contacts[i].name, contacts[i].email);
        send_email(contacts[i].email, msg.subject, msg.body);
    }
}

void send_email(char* email, char* subject, char* body) {
    printf("Sending email to %s with subject '%s' and body:\n%s", email, subject, body);
}

int main() {
    add_contact("John Doe", "john.doe@example.com");
    add_contact("Jane Doe", "jane.doe@example.com");

    send_message("Test message", "Hello world!");

    return 0;
}