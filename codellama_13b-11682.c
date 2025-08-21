//Code Llama-13B DATASET v1.0 Category: Mailing list manager ; Style: high level of detail
// mailing_list.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EMAILS 100

// Structure to store email addresses
typedef struct {
    char name[50];
    char email[50];
} Email;

// Structure to store email content
typedef struct {
    char subject[50];
    char body[50];
} EmailContent;

// Structure to store mailing list
typedef struct {
    Email emails[MAX_EMAILS];
    int num_emails;
} MailingList;

// Function to add an email to the mailing list
void add_email(MailingList *list, char *name, char *email) {
    if (list->num_emails < MAX_EMAILS) {
        strcpy(list->emails[list->num_emails].name, name);
        strcpy(list->emails[list->num_emails].email, email);
        list->num_emails++;
    }
}

// Function to send an email to all members of the mailing list
void send_email(MailingList *list, EmailContent *content) {
    for (int i = 0; i < list->num_emails; i++) {
        printf("Sending email to %s (%s):\n", list->emails[i].name, list->emails[i].email);
        printf("Subject: %s\n", content->subject);
        printf("Body: %s\n", content->body);
    }
}

int main() {
    MailingList list;
    EmailContent content;

    // Add some email addresses to the mailing list
    add_email(&list, "John Doe", "john.doe@example.com");
    add_email(&list, "Jane Doe", "jane.doe@example.com");
    add_email(&list, "Bob Smith", "bob.smith@example.com");

    // Set the email content
    strcpy(content.subject, "Hello from the mailing list manager");
    strcpy(content.body, "This is a test email sent from the mailing list manager.");

    // Send the email to all members of the mailing list
    send_email(&list, &content);

    return 0;
}