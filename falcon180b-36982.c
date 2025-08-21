//Falcon-180B DATASET v1.0 Category: Email Client ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_SUBJECT_LENGTH 100
#define MAX_BODY_LENGTH 1000
#define MAX_RECIPIENTS 10

typedef struct {
    char subject[MAX_SUBJECT_LENGTH];
    char body[MAX_BODY_LENGTH];
    time_t timestamp;
    int num_recipients;
    char recipients[MAX_RECIPIENTS][50];
} Email;

void send_email(Email* email) {
    printf("Sending email...\n");
    printf("Subject: %s\n", email->subject);
    printf("Body:\n%s\n", email->body);
    printf("Recipients:\n");
    for (int i = 0; i < email->num_recipients; i++) {
        printf("%s\n", email->recipients[i]);
    }
}

void receive_email(Email* email) {
    printf("Received email:\n");
    printf("Subject: %s\n", email->subject);
    printf("Body:\n%s\n", email->body);
    printf("Timestamp: %s\n", ctime(&email->timestamp));
    printf("Recipients:\n");
    for (int i = 0; i < email->num_recipients; i++) {
        printf("%s\n", email->recipients[i]);
    }
}

int main() {
    // Example usage
    Email email1;
    strcpy(email1.subject, "Test Email");
    strcpy(email1.body, "Hello, world!");
    email1.timestamp = time(NULL);
    email1.num_recipients = 2;
    strcpy(email1.recipients[0], "recipient1@example.com");
    strcpy(email1.recipients[1], "recipient2@example.com");
    send_email(&email1);

    Email email2;
    strcpy(email2.subject, "Another Test Email");
    strcpy(email2.body, "How are you doing?");
    email2.timestamp = time(NULL);
    email2.num_recipients = 1;
    strcpy(email2.recipients[0], "recipient3@example.com");
    receive_email(&email2);

    return 0;
}