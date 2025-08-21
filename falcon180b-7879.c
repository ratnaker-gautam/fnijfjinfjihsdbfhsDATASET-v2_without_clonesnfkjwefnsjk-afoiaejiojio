//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LEN 50
#define MAX_EMAIL_LEN 100
#define MAX_SUBJECTS 100
#define MAX_MESSAGES 1000

typedef struct {
    char name[MAX_NAME_LEN];
    char email[MAX_EMAIL_LEN];
} contact;

typedef struct {
    char subject[MAX_SUBJECTS];
    char message[MAX_MESSAGES];
    contact to[100];
    int num_to;
} email;

void add_contact(contact *contacts, int *num_contacts, char *name, char *email) {
    strcpy(contacts[*num_contacts].name, name);
    strcpy(contacts[*num_contacts].email, email);
    (*num_contacts)++;
}

void send_email(email *mail, contact *contacts, int num_contacts) {
    printf("Sending email to %s (%s)\n", mail->to[0].name, mail->to[0].email);
    printf("Subject: %s\n", mail->subject);
    printf("Message:\n%s\n", mail->message);
}

int main() {
    contact contacts[100];
    int num_contacts = 0;

    add_contact(contacts, &num_contacts, "John Doe", "john@example.com");
    add_contact(contacts, &num_contacts, "Jane Doe", "jane@example.com");

    email mail;
    strcpy(mail.subject, "Hello World!");
    strcpy(mail.message, "This is a test email.");
    mail.num_to = 1;
    mail.to[0] = contacts[0];

    send_email(&mail, contacts, num_contacts);

    return 0;
}