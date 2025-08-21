//Falcon-180B DATASET v1.0 Category: Email Client ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_EMAILS 100
#define MAX_EMAIL_LENGTH 1000
#define MAX_SUBJECT_LENGTH 100
#define MAX_BODY_LENGTH 1000

typedef struct email {
    char subject[MAX_SUBJECT_LENGTH];
    char body[MAX_BODY_LENGTH];
    time_t timestamp;
} Email;

Email emails[MAX_EMAILS];
int num_emails = 0;

void add_email(char* subject, char* body) {
    if (num_emails >= MAX_EMAILS) {
        printf("Error: Email limit reached.\n");
        return;
    }

    Email email;
    strcpy(email.subject, subject);
    strcpy(email.body, body);
    email.timestamp = time(NULL);

    emails[num_emails] = email;
    num_emails++;
}

void display_emails() {
    if (num_emails == 0) {
        printf("No emails found.\n");
        return;
    }

    for (int i = 0; i < num_emails; i++) {
        Email email = emails[i];
        printf("Email %d:\n");
        printf("Subject: %s\n", email.subject);
        printf("Body: %s\n", email.body);
        printf("Timestamp: %s\n\n", ctime(&email.timestamp));
    }
}

int main() {
    char input[MAX_EMAIL_LENGTH];

    while (1) {
        printf("Enter email (leave blank to exit):\n");
        fgets(input, MAX_EMAIL_LENGTH, stdin);

        if (input[0] == '\0') {
            break;
        }

        char* subject = strtok(input, "\n");
        char* body = strtok(NULL, "\n");

        if (subject == NULL || body == NULL) {
            printf("Invalid email format.\n");
            continue;
        }

        add_email(subject, body);
    }

    display_emails();

    return 0;
}