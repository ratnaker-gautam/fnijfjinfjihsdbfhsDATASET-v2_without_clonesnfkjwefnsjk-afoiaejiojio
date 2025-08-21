//Falcon-180B DATASET v1.0 Category: Email Client ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EMAIL_SIZE 1024 // maximum size of an email

// email structure
typedef struct {
    char from[MAX_EMAIL_SIZE];
    char to[MAX_EMAIL_SIZE];
    char subject[MAX_EMAIL_SIZE];
    char body[MAX_EMAIL_SIZE];
} Email;

// inbox structure
typedef struct {
    Email emails[MAX_EMAIL_SIZE];
    int num_emails;
} Inbox;

// create a new email
Email* create_email() {
    Email* new_email = (Email*)malloc(sizeof(Email));
    strcpy(new_email->from, "");
    strcpy(new_email->to, "");
    strcpy(new_email->subject, "");
    strcpy(new_email->body, "");
    return new_email;
}

// add an email to the inbox
void add_email(Inbox* inbox, Email* email) {
    inbox->emails[inbox->num_emails] = *email;
    inbox->num_emails++;
}

// print the inbox
void print_inbox(Inbox* inbox) {
    printf("Inbox:\n");
    for (int i = 0; i < inbox->num_emails; i++) {
        printf("From: %s\nTo: %s\nSubject: %s\nBody:\n%s\n\n", inbox->emails[i].from, inbox->emails[i].to, inbox->emails[i].subject, inbox->emails[i].body);
    }
}

// main function
int main() {
    // create a new inbox
    Inbox inbox = {0};

    // create a new email
    Email* email = create_email();

    // set the email details
    strcpy(email->from, "sender@example.com");
    strcpy(email->to, "recipient@example.com");
    strcpy(email->subject, "Test Email");
    strcpy(email->body, "This is a test email. ");

    // add the email to the inbox
    add_email(&inbox, email);

    // print the inbox
    print_inbox(&inbox);

    return 0;
}