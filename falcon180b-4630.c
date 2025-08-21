//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LEN 50
#define MAX_EMAIL_LEN 100
#define MAX_SUBJECT_LEN 200
#define MAX_BODY_LEN 1000

typedef struct {
    char name[MAX_NAME_LEN];
    char email[MAX_EMAIL_LEN];
} contact;

typedef struct {
    char subject[MAX_SUBJECT_LEN];
    char body[MAX_BODY_LEN];
    contact sender;
} email;

contact contacts[100];
email emails[100];
int num_contacts = 0, num_emails = 0;

void add_contact(char* name, char* email) {
    strcpy(contacts[num_contacts].name, name);
    strcpy(contacts[num_contacts].email, email);
    num_contacts++;
}

void send_email(char* subject, char* body, char* sender_name, char* sender_email) {
    strcpy(emails[num_emails].subject, subject);
    strcpy(emails[num_emails].body, body);
    strcpy(emails[num_emails].sender.name, sender_name);
    strcpy(emails[num_emails].sender.email, sender_email);
    num_emails++;
}

void print_contacts() {
    printf("Contacts:\n");
    for (int i = 0; i < num_contacts; i++) {
        printf("%s - %s\n", contacts[i].name, contacts[i].email);
    }
}

void print_emails() {
    printf("\nEmails:\n");
    for (int i = 0; i < num_emails; i++) {
        printf("From: %s - %s\nSubject: %s\n\n%s\n", emails[i].sender.name, emails[i].sender.email, emails[i].subject, emails[i].body);
    }
}

void send_emails() {
    for (int i = 0; i < num_emails; i++) {
        printf("Sending email from %s to %s with subject %s\n", emails[i].sender.name, emails[i].sender.email, emails[i].subject);
    }
}

int main() {
    add_contact("John Doe", "johndoe@example.com");
    add_contact("Jane Doe", "janedoe@example.com");

    send_email("Hello World", "Testing the mailing list manager", "John Doe", "johndoe@example.com");
    send_email("How are you?", "I hope this email finds you well", "Jane Doe", "janedoe@example.com");

    print_contacts();
    print_emails();
    send_emails();

    return 0;
}