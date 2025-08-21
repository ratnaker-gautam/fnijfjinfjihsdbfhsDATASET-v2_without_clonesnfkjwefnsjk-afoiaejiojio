//Falcon-180B DATASET v1.0 Category: Email Client ; Style: scientific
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
        printf("Error: email limit reached.\n");
        return;
    }

    Email email;
    strcpy(email.subject, subject);
    strcpy(email.body, body);
    email.timestamp = time(NULL);

    emails[num_emails] = email;
    num_emails++;
}

void print_emails() {
    printf("Subject\tTimestamp\n");
    for (int i = 0; i < num_emails; i++) {
        Email email = emails[i];
        printf("%s\t%s\n", email.subject, ctime(&email.timestamp));
    }
}

int main() {
    add_email("Test Email", "This is a test email.");
    add_email("Another Email", "This is another email.");

    print_emails();

    return 0;
}