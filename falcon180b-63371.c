//Falcon-180B DATASET v1.0 Category: Email Client ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_SUBJECT_LENGTH 100
#define MAX_EMAIL_LENGTH 1000
#define MAX_ATTACHMENTS 10
#define DELIMITER ","

typedef struct {
    char name[MAX_EMAIL_LENGTH];
    char email[MAX_EMAIL_LENGTH];
} Contact;

typedef struct {
    char filename[MAX_EMAIL_LENGTH];
    char content[MAX_EMAIL_LENGTH];
} Attachment;

typedef struct {
    char subject[MAX_SUBJECT_LENGTH];
    char body[MAX_EMAIL_LENGTH];
    Contact recipient;
    int num_attachments;
    Attachment attachments[MAX_ATTACHMENTS];
} Email;

void send_email(Email *email) {
    printf("Sending email to %s (%s)\n", email->recipient.name, email->recipient.email);
    printf("Subject: %s\n", email->subject);
    printf("Body:\n%s\n", email->body);

    for (int i = 0; i < email->num_attachments; i++) {
        printf("Attachment %d:\n%s\n", i + 1, email->attachments[i].content);
    }
}

int main() {
    Email email;

    // Set recipient
    strcpy(email.recipient.name, "John Doe");
    strcpy(email.recipient.email, "john.doe@example.com");

    // Set subject and body
    strcpy(email.subject, "Test Email");
    strcpy(email.body, "This is a test email sent from the C Email Client.\n");

    // Add attachment
    email.num_attachments = 1;
    strcpy(email.attachments[0].filename, "test.txt");
    strcpy(email.attachments[0].content, "This is a test attachment.\n");

    send_email(&email);

    return 0;
}