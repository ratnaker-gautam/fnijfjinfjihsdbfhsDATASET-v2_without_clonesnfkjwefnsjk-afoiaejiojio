//Falcon-180B DATASET v1.0 Category: Email Client ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_EMAIL_LENGTH 1000
#define MAX_SUBJECT_LENGTH 100
#define MAX_BODY_LENGTH 1000

typedef struct {
    char email[MAX_EMAIL_LENGTH];
    char subject[MAX_SUBJECT_LENGTH];
    char body[MAX_BODY_LENGTH];
} Email;

Email emails[100];
int num_emails = 0;

void add_email(Email email) {
    if (num_emails < 100) {
        emails[num_emails] = email;
        num_emails++;
    }
}

void print_emails() {
    for (int i = 0; i < num_emails; i++) {
        printf("From: %s\n", emails[i].email);
        printf("Subject: %s\n", emails[i].subject);
        printf("Body:\n%s\n\n", emails[i].body);
    }
}

int main() {
    Email new_email;
    char input[MAX_EMAIL_LENGTH + MAX_SUBJECT_LENGTH + MAX_BODY_LENGTH];
    char *token;

    while (1) {
        printf("Enter email address, subject, and body (separated by spaces):\n");
        fgets(input, sizeof(input), stdin);

        token = strtok(input, " ");
        if (token == NULL) {
            printf("Invalid input.\n");
            continue;
        }

        strcpy(new_email.email, token);

        token = strtok(NULL, " ");
        if (token == NULL) {
            printf("Invalid input.\n");
            continue;
        }

        strcpy(new_email.subject, token);

        token = strtok(NULL, " ");
        if (token == NULL) {
            printf("Invalid input.\n");
            continue;
        }

        strcpy(new_email.body, token);

        add_email(new_email);
    }

    print_emails();

    return 0;
}