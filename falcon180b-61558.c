//Falcon-180B DATASET v1.0 Category: Email Client ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_EMAIL_SIZE 1024
#define MAX_SUBJECT_SIZE 256
#define MAX_RECIPIENTS_NUMBER 10
#define MAX_RECIPIENT_SIZE 256

typedef struct {
    char from[MAX_RECIPIENT_SIZE];
    char to[MAX_RECIPIENT_SIZE];
    char subject[MAX_SUBJECT_SIZE];
    char body[MAX_EMAIL_SIZE];
    time_t timestamp;
} Email;

Email emails[100];
int num_emails = 0;

void add_email(Email email) {
    emails[num_emails] = email;
    num_emails++;
}

void print_email(Email email) {
    printf("From: %s\n", email.from);
    printf("To: %s\n", email.to);
    printf("Subject: %s\n", email.subject);
    printf("Body:\n%s\n", email.body);
    printf("Timestamp: %s\n\n", ctime(&email.timestamp));
}

void print_all_emails() {
    for (int i = 0; i < num_emails; i++) {
        print_email(emails[i]);
    }
}

int main() {
    Email email;
    char input[MAX_EMAIL_SIZE];

    while (1) {
        printf("Enter command: ");
        fgets(input, MAX_EMAIL_SIZE, stdin);

        if (strncmp(input, "add", 3) == 0) {
            strtok(input, " ");
            strcpy(email.from, input);
            strtok(NULL, " ");
            strcpy(email.to, input);
            strtok(NULL, " ");
            strcpy(email.subject, input);
            strtok(NULL, " ");
            strcpy(email.body, input);
            email.timestamp = time(NULL);
            add_email(email);
        } else if (strncmp(input, "print", 5) == 0) {
            print_all_emails();
        } else if (strncmp(input, "exit", 4) == 0) {
            break;
        } else {
            printf("Invalid command\n");
        }
    }

    return 0;
}