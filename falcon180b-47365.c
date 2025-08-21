//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 100
#define MAX_EMAIL_LENGTH 100
#define MAX_SUBJECTS 100
#define MAX_BODY 1000

typedef struct {
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAIL_LENGTH];
} Contact;

typedef struct {
    char subject[MAX_SUBJECTS];
    char body[MAX_BODY];
    Contact* recipients;
    int num_recipients;
} Email;

void add_contact(Contact* contacts, int num_contacts, char* name, char* email) {
    for (int i = 0; i < num_contacts; i++) {
        if (strcmp(contacts[i].email, email) == 0) {
            strcpy(contacts[i].name, name);
            return;
        }
    }
    strcpy(contacts[num_contacts].name, name);
    strcpy(contacts[num_contacts].email, email);
    num_contacts++;
}

void send_email(Email* email, Contact* contacts, int num_contacts) {
    printf("Sending email to %s about %s:\n%s\n", email->recipients[0].name, email->subject, email->body);
}

int main() {
    Contact contacts[10];
    int num_contacts = 0;

    add_contact(contacts, num_contacts, "John Doe", "john@example.com");
    add_contact(contacts, num_contacts, "Jane Doe", "jane@example.com");

    Email email;
    strcpy(email.subject, "Test Email");
    strcpy(email.body, "Hello World!");
    email.recipients = &contacts[0];
    email.num_recipients = 1;

    send_email(&email, contacts, num_contacts);

    return 0;
}