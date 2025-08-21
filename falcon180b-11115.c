//Falcon-180B DATASET v1.0 Category: Email Client ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SUBJECT_LENGTH 100
#define MAX_BODY_LENGTH 1000
#define MAX_RECIPIENTS 10

typedef struct {
    char name[MAX_SUBJECT_LENGTH];
    char email[MAX_SUBJECT_LENGTH];
} Recipient;

typedef struct {
    char subject[MAX_SUBJECT_LENGTH];
    char body[MAX_BODY_LENGTH];
    int num_recipients;
    Recipient recipients[MAX_RECIPIENTS];
} Email;

void send_email(Email* email) {
    printf("Sending email...\n");
    printf("Subject: %s\n", email->subject);
    printf("Body:\n%s\n", email->body);
    printf("Recipients:\n");
    for (int i = 0; i < email->num_recipients; i++) {
        printf("Name: %s\nEmail: %s\n", email->recipients[i].name, email->recipients[i].email);
    }
}

int main() {
    Email email;

    // Set email properties
    strcpy(email.subject, "Test Email");
    strcpy(email.body, "Hello, world!");

    // Add recipients
    email.num_recipients = 2;
    strcpy(email.recipients[0].name, "John Doe");
    strcpy(email.recipients[0].email, "john.doe@example.com");
    strcpy(email.recipients[1].name, "Jane Doe");
    strcpy(email.recipients[1].email, "jane.doe@example.com");

    // Send email
    send_email(&email);

    return 0;
}