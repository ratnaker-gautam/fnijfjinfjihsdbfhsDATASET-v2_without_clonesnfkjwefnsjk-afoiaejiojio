//Falcon-180B DATASET v1.0 Category: Email Client ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <stdbool.h>

#define MAX_EMAILS 100
#define MAX_SUBJECT_LENGTH 50
#define MAX_BODY_LENGTH 500
#define MAX_ATTACHMENTS 5

typedef struct email {
    char subject[MAX_SUBJECT_LENGTH];
    char body[MAX_BODY_LENGTH];
    time_t timestamp;
    bool has_attachment;
    char attachments[MAX_ATTACHMENTS][100];
    int num_attachments;
} Email;

Email emails[MAX_EMAILS];
int num_emails = 0;

void send_email(char* recipient, char* subject, char* body) {
    printf("Sending email to %s with subject '%s' and body '%s'\n", recipient, subject, body);
}

void receive_email(char* sender, char* subject, char* body) {
    printf("Received email from %s with subject '%s' and body '%s'\n", sender, subject, body);
}

void list_emails() {
    printf("Listing emails:\n");
    for (int i = 0; i < num_emails; i++) {
        printf("%d. From: %s\nSubject: %s\nBody:\n%s\n", i+1, emails[i].body, emails[i].subject, emails[i].body);
    }
}

int main() {
    srand(time(NULL));
    char input[1000];
    while (true) {
        printf("Enter command: ");
        fgets(input, sizeof(input), stdin);
        char* command = strtok(input, " ");
        if (command == NULL) {
            continue;
        }
        if (strcmp(command, "send") == 0) {
            char* recipient = strtok(NULL, " ");
            if (recipient == NULL) {
                printf("Invalid recipient\n");
                continue;
            }
            char* subject = strtok(NULL, " ");
            if (subject == NULL) {
                printf("Invalid subject\n");
                continue;
            }
            char* body = strtok(NULL, "\n");
            if (body == NULL) {
                printf("Invalid body\n");
                continue;
            }
            send_email(recipient, subject, body);
        } else if (strcmp(command, "receive") == 0) {
            char* sender = strtok(NULL, " ");
            if (sender == NULL) {
                printf("Invalid sender\n");
                continue;
            }
            char* subject = strtok(NULL, " ");
            if (subject == NULL) {
                printf("Invalid subject\n");
                continue;
            }
            char* body = strtok(NULL, "\n");
            if (body == NULL) {
                printf("Invalid body\n");
                continue;
            }
            receive_email(sender, subject, body);
        } else if (strcmp(command, "list") == 0) {
            list_emails();
        } else {
            printf("Invalid command\n");
        }
    }
    return 0;
}