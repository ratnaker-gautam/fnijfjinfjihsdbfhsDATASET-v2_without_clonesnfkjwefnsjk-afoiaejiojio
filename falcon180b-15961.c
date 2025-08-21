//Falcon-180B DATASET v1.0 Category: Email Client ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_SUBJECT_LENGTH 100
#define MAX_BODY_LENGTH 1000
#define MAX_RECIPIENTS 10
#define MAX_EMAILS 100

typedef struct {
    char subject[MAX_SUBJECT_LENGTH];
    char body[MAX_BODY_LENGTH];
    char from[MAX_SUBJECT_LENGTH];
    char to[MAX_RECIPIENTS][MAX_SUBJECT_LENGTH];
    int num_recipients;
    time_t timestamp;
} Email;

Email emails[MAX_EMAILS];
int num_emails = 0;

void add_email() {
    if (num_emails >= MAX_EMAILS) {
        printf("Error: Email limit reached.\n");
        return;
    }

    Email new_email;
    strcpy(new_email.subject, "");
    strcpy(new_email.body, "");
    strcpy(new_email.from, "");
    new_email.num_recipients = 0;
    new_email.timestamp = time(NULL);

    emails[num_emails] = new_email;
    num_emails++;
}

void print_emails() {
    if (num_emails == 0) {
        printf("No emails found.\n");
        return;
    }

    for (int i = 0; i < num_emails; i++) {
        printf("Email %d:\n", i + 1);
        printf("Subject: %s\n", emails[i].subject);
        printf("Body:\n%s\n", emails[i].body);
        printf("From: %s\n", emails[i].from);
        printf("To:");
        for (int j = 0; j < emails[i].num_recipients; j++) {
            printf(" %s", emails[i].to[j]);
        }
        printf("\nTimestamp: %s", ctime(&emails[i].timestamp));
    }
}

int main() {
    add_email();
    add_email();
    add_email();

    print_emails();

    return 0;
}