//Falcon-180B DATASET v1.0 Category: Email Client ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_EMAILS 1000
#define MAX_EMAIL_LENGTH 5000
#define MAX_SUBJECT_LENGTH 100
#define MAX_FROM_LENGTH 100

typedef struct email {
    char from[MAX_FROM_LENGTH];
    char subject[MAX_SUBJECT_LENGTH];
    char body[MAX_EMAIL_LENGTH];
    time_t timestamp;
} Email;

Email emails[MAX_EMAILS];
int num_emails = 0;

void add_email(const char* from, const char* subject, const char* body) {
    if (num_emails >= MAX_EMAILS) {
        printf("Error: too many emails\n");
        return;
    }

    Email* email = &emails[num_emails];
    strncpy(email->from, from, MAX_FROM_LENGTH);
    strncpy(email->subject, subject, MAX_SUBJECT_LENGTH);
    strncpy(email->body, body, MAX_EMAIL_LENGTH);
    email->timestamp = time(NULL);

    num_emails++;
}

void print_emails() {
    printf("Total emails: %d\n", num_emails);
    for (int i = 0; i < num_emails; i++) {
        Email* email = &emails[i];
        printf("From: %s\n", email->from);
        printf("Subject: %s\n", email->subject);
        printf("Body: %s\n", email->body);
        printf("Timestamp: %s\n\n", ctime(&email->timestamp));
    }
}

int main() {
    add_email("john@example.com", "Hello world", "This is a test email. ");
    add_email("jane@example.com", "Testing email client", "Hope this works! ");

    print_emails();

    return 0;
}