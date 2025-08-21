//Falcon-180B DATASET v1.0 Category: Email Client ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_EMAIL_LENGTH 1024
#define MAX_SUBJECT_LENGTH 64
#define MAX_RECIPIENTS 10

typedef struct email {
    char subject[MAX_SUBJECT_LENGTH];
    char body[MAX_EMAIL_LENGTH];
    char recipient[MAX_RECIPIENTS][64];
    int num_recipients;
} Email;

Email *create_email() {
    Email *email = (Email *)malloc(sizeof(Email));
    if (!email) {
        printf("Error: Failed to allocate memory for email.\n");
        exit(1);
    }
    memset(email->subject, 0, MAX_SUBJECT_LENGTH);
    memset(email->body, 0, MAX_EMAIL_LENGTH);
    email->num_recipients = 0;
    return email;
}

void add_recipient(Email *email, const char *recipient) {
    if (email->num_recipients >= MAX_RECIPIENTS) {
        printf("Error: Maximum number of recipients reached.\n");
        exit(1);
    }
    strncpy(email->recipient[email->num_recipients], recipient, 64);
    email->num_recipients++;
}

void send_email(Email *email) {
    printf("Sending email...\n");
    printf("Subject: %s\n", email->subject);
    printf("Body:\n%s\n", email->body);
    for (int i = 0; i < email->num_recipients; i++) {
        printf("Recipient %d: %s\n", i + 1, email->recipient[i]);
    }
}

int main() {
    Email *email = create_email();
    add_recipient(email, "recipient1@example.com");
    add_recipient(email, "recipient2@example.com");
    strncpy(email->subject, "Test Email", MAX_SUBJECT_LENGTH);
    strncpy(email->body, "This is a test email sent from the C Email Client.", MAX_EMAIL_LENGTH);
    send_email(email);
    free(email);
    return 0;
}