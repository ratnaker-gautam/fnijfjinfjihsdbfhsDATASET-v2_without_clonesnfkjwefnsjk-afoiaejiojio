//Falcon-180B DATASET v1.0 Category: Email Client ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_EMAILS 100
#define MAX_SUBJECT_LENGTH 100
#define MAX_BODY_LENGTH 1000

typedef struct email {
    char subject[MAX_SUBJECT_LENGTH];
    char body[MAX_BODY_LENGTH];
    time_t timestamp;
} Email;

Email emails[MAX_EMAILS];
int num_emails = 0;

void add_email(char *subject, char *body) {
    if (num_emails >= MAX_EMAILS) {
        printf("Error: Email inbox is full.\n");
        return;
    }

    Email email;
    strcpy(email.subject, subject);
    strcpy(email.body, body);
    email.timestamp = time(NULL);

    emails[num_emails++] = email;
}

void print_emails() {
    if (num_emails == 0) {
        printf("Inbox is empty.\n");
        return;
    }

    printf("Inbox:\n");
    for (int i = 0; i < num_emails; i++) {
        Email email = emails[i];
        printf("%d. %s\n%s\n", i+1, email.subject, email.body);
    }
}

int main() {
    add_email("Hello World", "This is a test email.");
    add_email("Test Email", "This is another test email.");

    print_emails();

    return 0;
}