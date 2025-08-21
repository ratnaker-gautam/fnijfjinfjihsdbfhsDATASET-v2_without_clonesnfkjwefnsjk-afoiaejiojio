//Falcon-180B DATASET v1.0 Category: Email Client ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_EMAIL_LENGTH 1024
#define MAX_SUBJECT_LENGTH 256
#define MAX_RECIPIENTS 10
#define MAX_ATTACHMENTS 10

typedef struct {
    char name[MAX_EMAIL_LENGTH];
    char email[MAX_EMAIL_LENGTH];
} recipient_t;

typedef struct {
    char filename[MAX_EMAIL_LENGTH];
    int size;
} attachment_t;

typedef struct {
    char from[MAX_EMAIL_LENGTH];
    char to[MAX_EMAIL_LENGTH];
    char subject[MAX_SUBJECT_LENGTH];
    char message[MAX_EMAIL_LENGTH];
    int num_recipients;
    recipient_t recipients[MAX_RECIPIENTS];
    int num_attachments;
    attachment_t attachments[MAX_ATTACHMENTS];
    time_t timestamp;
} email_t;

void print_email(email_t *email) {
    printf("From: %s\n", email->from);
    printf("To: %s\n", email->to);
    printf("Subject: %s\n", email->subject);
    printf("Timestamp: %s\n", ctime(&email->timestamp));
    printf("Message:\n%s\n", email->message);
    printf("Number of recipients: %d\n", email->num_recipients);
    for (int i = 0; i < email->num_recipients; i++) {
        printf("Recipient %d:\nName: %s\nEmail: %s\n", i+1, email->recipients[i].name, email->recipients[i].email);
    }
    printf("Number of attachments: %d\n", email->num_attachments);
    for (int i = 0; i < email->num_attachments; i++) {
        printf("Attachment %d:\nFilename: %s\nSize: %d bytes\n", i+1, email->attachments[i].filename, email->attachments[i].size);
    }
}

int main() {
    email_t email;
    strcpy(email.from, "sender@example.com");
    strcpy(email.to, "recipient@example.com");
    strcpy(email.subject, "Test email");
    strcpy(email.message, "This is a test email sent using the email client program.\n");
    email.num_recipients = 1;
    strcpy(email.recipients[0].name, "John Doe");
    strcpy(email.recipients[0].email, "john.doe@example.com");
    email.num_attachments = 1;
    strcpy(email.attachments[0].filename, "test.txt");
    email.attachments[0].size = 10;
    email.timestamp = time(NULL);
    print_email(&email);
    return 0;
}