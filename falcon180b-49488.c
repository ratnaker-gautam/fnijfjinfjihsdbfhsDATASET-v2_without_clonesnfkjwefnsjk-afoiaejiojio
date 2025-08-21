//Falcon-180B DATASET v1.0 Category: Email Client ; Style: immersive
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <time.h>

#define MAX_SUBJECT_LENGTH 100
#define MAX_BODY_LENGTH 1000
#define MAX_RECIPIENTS 10
#define MAX_ATTACHMENTS 5

typedef struct {
    char subject[MAX_SUBJECT_LENGTH];
    char body[MAX_BODY_LENGTH];
    char sender[100];
    char recipients[MAX_RECIPIENTS][100];
    int num_recipients;
    char attachments[MAX_ATTACHMENTS][100];
    int num_attachments;
    time_t timestamp;
} Email;

void send_email(Email* email) {
    printf("Sending email...\n");
    printf("Subject: %s\n", email->subject);
    printf("Sender: %s\n", email->sender);
    printf("Recipients:\n");
    for (int i = 0; i < email->num_recipients; i++) {
        printf("%s\n", email->recipients[i]);
    }
    printf("Attachments:\n");
    for (int i = 0; i < email->num_attachments; i++) {
        printf("%s\n", email->attachments[i]);
    }
    printf("Timestamp: %s\n", ctime(&email->timestamp));
}

int main() {
    Email email;

    // Set the email properties
    strcpy(email.subject, "Test Email");
    strcpy(email.body, "This is a test email sent from the C Email Client.");
    strcpy(email.sender, "sender@example.com");

    // Add recipients
    email.num_recipients = 2;
    strcpy(email.recipients[0], "recipient1@example.com");
    strcpy(email.recipients[1], "recipient2@example.com");

    // Add attachments
    email.num_attachments = 1;
    strcpy(email.attachments[0], "attachment.txt");

    // Set the timestamp
    time_t now = time(NULL);
    email.timestamp = now;

    // Send the email
    send_email(&email);

    return 0;
}