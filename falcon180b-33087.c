//Falcon-180B DATASET v1.0 Category: Email Client ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EMAILS 100
#define MAX_SUBJECT_LENGTH 100
#define MAX_BODY_LENGTH 1000

typedef struct {
    char subject[MAX_SUBJECT_LENGTH];
    char body[MAX_BODY_LENGTH];
} Email;

int num_emails = 0;
Email emails[MAX_EMAILS];

void add_email(char* subject, char* body) {
    if (num_emails >= MAX_EMAILS) {
        printf("Error: Maximum number of emails reached.\n");
        return;
    }

    strcpy(emails[num_emails].subject, subject);
    strcpy(emails[num_emails].body, body);

    num_emails++;
}

void print_emails() {
    if (num_emails == 0) {
        printf("No emails found.\n");
        return;
    }

    for (int i = 0; i < num_emails; i++) {
        printf("Subject: %s\n", emails[i].subject);
        printf("Body:\n%s\n\n", emails[i].body);
    }
}

int main() {
    char input[1000];

    while (1) {
        printf("Enter command: ");
        fgets(input, sizeof(input), stdin);

        if (strcmp(input, "exit") == 0) {
            break;
        } else if (strcmp(input, "add_email") == 0) {
            char subject[MAX_SUBJECT_LENGTH];
            char body[MAX_BODY_LENGTH];

            printf("Enter email subject: ");
            fgets(subject, sizeof(subject), stdin);
            strtok(subject, "\n");

            printf("Enter email body: ");
            fgets(body, sizeof(body), stdin);
            strtok(body, "\n");

            add_email(subject, body);
        } else if (strcmp(input, "print_emails") == 0) {
            print_emails();
        } else {
            printf("Invalid command.\n");
        }
    }

    return 0;
}