//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_EMAILS 1000
#define MAX_EMAIL_LENGTH 100
#define MAX_NAME_LENGTH 50

typedef struct {
    char email[MAX_EMAIL_LENGTH];
    char name[MAX_NAME_LENGTH];
} Email;

Email emails[MAX_EMAILS];
int num_emails = 0;

void add_email(char* email, char* name) {
    if (num_emails >= MAX_EMAILS) {
        printf("Error: Maximum number of emails reached.\n");
        return;
    }
    strcpy(emails[num_emails].email, email);
    strcpy(emails[num_emails].name, name);
    num_emails++;
}

void send_email(char* subject, char* message) {
    for (int i = 0; i < num_emails; i++) {
        printf("Sending email to %s (%s)\n", emails[i].name, emails[i].email);
    }
}

void main() {
    char input[MAX_EMAIL_LENGTH];
    while (1) {
        printf("Enter an email address (or type 'quit' to exit):\n");
        scanf("%s", input);
        if (strcmp(input, "quit") == 0) {
            break;
        }
        char* token = strtok(input, "@");
        if (token == NULL) {
            printf("Invalid email address.\n");
            continue;
        }
        char* name = strtok(NULL, "@");
        if (name == NULL) {
            printf("Invalid email address.\n");
            continue;
        }
        add_email(input, name);
    }
    printf("Total number of emails: %d\n", num_emails);
    send_email("Test message", "Hello, this is a test message!");
    return 0;
}