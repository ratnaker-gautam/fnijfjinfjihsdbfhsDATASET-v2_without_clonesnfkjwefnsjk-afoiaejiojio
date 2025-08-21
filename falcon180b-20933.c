//Falcon-180B DATASET v1.0 Category: Email Client ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_EMAILS 100
#define MAX_SUBJECT_LENGTH 100
#define MAX_BODY_LENGTH 1000

typedef struct {
    char subject[MAX_SUBJECT_LENGTH];
    char body[MAX_BODY_LENGTH];
    time_t timestamp;
} Email;

Email emails[MAX_EMAILS];
int num_emails = 0;

void add_email(char* subject, char* body) {
    if (num_emails >= MAX_EMAILS) {
        printf("Error: Too many emails.\n");
        return;
    }

    Email email;
    strncpy(email.subject, subject, MAX_SUBJECT_LENGTH);
    strncpy(email.body, body, MAX_BODY_LENGTH);
    email.timestamp = time(NULL);

    emails[num_emails++] = email;
}

void print_emails() {
    if (num_emails == 0) {
        printf("No emails found.\n");
        return;
    }

    printf("Subject\tTimestamp\tBody\n");
    for (int i = 0; i < num_emails; i++) {
        printf("%s\t%s\t%s\n", emails[i].subject, ctime(&emails[i].timestamp), emails[i].body);
    }
}

int main() {
    add_email("Test Email", "This is a test email.");
    add_email("Another Email", "This is another test email.");

    print_emails();

    return 0;
}