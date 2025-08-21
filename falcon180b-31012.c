//Falcon-180B DATASET v1.0 Category: Email Client ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_EMAILS 100
#define MAX_EMAIL_LEN 1000
#define MAX_SUBJECT_LEN 100
#define MAX_BODY_LEN 1000
#define MAX_FROM_LEN 100
#define MAX_TO_LEN 100
#define MAX_CC_LEN 100
#define MAX_BCC_LEN 100

typedef struct {
    char from[MAX_FROM_LEN];
    char to[MAX_TO_LEN];
    char cc[MAX_CC_LEN];
    char bcc[MAX_BCC_LEN];
    char subject[MAX_SUBJECT_LEN];
    char body[MAX_BODY_LEN];
    time_t timestamp;
} email_t;

int num_emails = 0;
email_t emails[MAX_EMAILS];

void add_email(char* from, char* to, char* cc, char* bcc, char* subject, char* body) {
    if (num_emails >= MAX_EMAILS) {
        printf("Error: Email limit reached.\n");
        return;
    }

    email_t new_email;
    strcpy(new_email.from, from);
    strcpy(new_email.to, to);
    strcpy(new_email.cc, cc);
    strcpy(new_email.bcc, bcc);
    strcpy(new_email.subject, subject);
    strcpy(new_email.body, body);
    new_email.timestamp = time(NULL);

    emails[num_emails++] = new_email;
}

void print_emails() {
    printf("---------------------\n");
    printf("Email List (%d emails)\n", num_emails);
    printf("---------------------\n");

    for (int i = 0; i < num_emails; i++) {
        email_t email = emails[i];
        printf("%s -> %s\n", email.from, email.to);
        printf("CC: %s\n", email.cc);
        printf("BCC: %s\n", email.bcc);
        printf("Subject: %s\n", email.subject);
        printf("Body:\n%s\n", email.body);
        printf("Timestamp: %s\n", ctime(&email.timestamp));
        printf("\n");
    }
}

int main() {
    add_email("sender@example.com", "recipient@example.com", "", "", "Hello, world!", "");
    add_email("sender2@example.com", "recipient2@example.com", "", "", "How are you?", "");
    print_emails();

    return 0;
}