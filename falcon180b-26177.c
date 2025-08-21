//Falcon-180B DATASET v1.0 Category: Email Client ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_SUBJECT_LENGTH 100
#define MAX_RECIPIENTS 100
#define MAX_EMAIL_LENGTH 1000
#define MAX_ATTACHMENTS 10

typedef struct {
    char subject[MAX_SUBJECT_LENGTH];
    char recipients[MAX_RECIPIENTS][MAX_EMAIL_LENGTH];
    char body[MAX_EMAIL_LENGTH];
    char attachments[MAX_ATTACHMENTS][MAX_EMAIL_LENGTH];
    time_t timestamp;
} Email;

Email create_email() {
    Email email;
    email.timestamp = time(NULL);
    return email;
}

void add_recipient(Email* email, char* recipient) {
    int i = 0;
    while (i < MAX_RECIPIENTS && email->recipients[i][0]!= '\0') {
        i++;
    }
    strcpy(email->recipients[i], recipient);
}

void set_subject(Email* email, char* subject) {
    strcpy(email->subject, subject);
}

void set_body(Email* email, char* body) {
    strcpy(email->body, body);
}

void add_attachment(Email* email, char* attachment) {
    int i = 0;
    while (i < MAX_ATTACHMENTS && email->attachments[i][0]!= '\0') {
        i++;
    }
    strcpy(email->attachments[i], attachment);
}

void send_email(Email email) {
    printf("Sending email:\n");
    printf("Subject: %s\n", email.subject);
    printf("Recipients:");
    for (int i = 0; i < MAX_RECIPIENTS && email.recipients[i][0]!= '\0'; i++) {
        printf(" %s", email.recipients[i]);
    }
    printf("\n");
    printf("Body:\n%s", email.body);
    for (int i = 0; i < MAX_ATTACHMENTS && email.attachments[i][0]!= '\0'; i++) {
        printf("\nAttachment %d:\n%s", i+1, email.attachments[i]);
    }
}

int main() {
    Email email = create_email();
    add_recipient(&email, "recipient1@example.com");
    add_recipient(&email, "recipient2@example.com");
    set_subject(&email, "Test email");
    set_body(&email, "Hello, world!");
    add_attachment(&email, "attachment1.txt");
    send_email(email);
    return 0;
}