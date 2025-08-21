//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_EMAIL_LENGTH 100
#define MAX_NAME_LENGTH 50
#define MAX_SUBJECT_LENGTH 100
#define MAX_MESSAGE_LENGTH 1000

typedef struct {
    char email[MAX_EMAIL_LENGTH];
    char name[MAX_NAME_LENGTH];
    char subject[MAX_SUBJECT_LENGTH];
    char message[MAX_MESSAGE_LENGTH];
} Email;

Email emails[100];
int num_emails = 0;

void add_email(char* email, char* name, char* subject, char* message) {
    strcpy(emails[num_emails].email, email);
    strcpy(emails[num_emails].name, name);
    strcpy(emails[num_emails].subject, subject);
    strcpy(emails[num_emails].message, message);
    num_emails++;
}

void send_emails() {
    for (int i = 0; i < num_emails; i++) {
        printf("Sending email to %s (%s)\n", emails[i].name, emails[i].email);
        printf("Subject: %s\n", emails[i].subject);
        printf("Message:\n%s\n", emails[i].message);
    }
}

void main() {
    char input[1000];
    char email[MAX_EMAIL_LENGTH];
    char name[MAX_NAME_LENGTH];
    char subject[MAX_SUBJECT_LENGTH];
    char message[MAX_MESSAGE_LENGTH];

    printf("Cyberpunk Mailing List Manager\n");
    printf("Enter your commands:\n");

    while (1) {
        printf("> ");
        fgets(input, 1000, stdin);

        if (strncmp(input, "add", 3) == 0) {
            sscanf(input, "add %s %s %s %s", email, name, subject, message);
            add_email(email, name, subject, message);
        } else if (strncmp(input, "send", 4) == 0) {
            send_emails();
        } else if (strncmp(input, "exit", 4) == 0) {
            break;
        } else {
            printf("Invalid command\n");
        }
    }
}