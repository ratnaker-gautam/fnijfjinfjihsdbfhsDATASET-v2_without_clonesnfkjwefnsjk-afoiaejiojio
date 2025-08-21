//Falcon-180B DATASET v1.0 Category: Email Client ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <stdbool.h>

#define MAX_EMAILS 100
#define MAX_SUBJECT_LENGTH 80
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
        printf("Error: email inbox is full!\n");
        return;
    }

    Email email;
    strncpy(email.subject, subject, MAX_SUBJECT_LENGTH);
    strncpy(email.body, body, MAX_BODY_LENGTH);
    email.timestamp = time(NULL);

    emails[num_emails] = email;
    num_emails++;
}

void print_inbox() {
    printf("Inbox:\n");
    for (int i = 0; i < num_emails; i++) {
        printf("%d. %s\n%s\n", i + 1, emails[i].subject, emails[i].body);
    }
}

int main() {
    char input[MAX_BODY_LENGTH];
    while (true) {
        printf("> ");
        fgets(input, MAX_BODY_LENGTH, stdin);

        char *command = strtok(input, " ");
        if (command == NULL) {
            continue;
        }

        if (strcmp(command, "add") == 0) {
            char *subject = strtok(NULL, " ");
            char *body = strtok(NULL, "\n");

            if (subject == NULL || body == NULL) {
                printf("Error: email subject and body are required.\n");
            } else {
                add_email(subject, body);
            }
        } else if (strcmp(command, "print") == 0) {
            print_inbox();
        } else {
            printf("Error: unknown command.\n");
        }
    }

    return 0;
}