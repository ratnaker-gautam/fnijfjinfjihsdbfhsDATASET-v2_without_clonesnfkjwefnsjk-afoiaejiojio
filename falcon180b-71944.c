//Falcon-180B DATASET v1.0 Category: Email Client ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <stdbool.h>

#define MAX_SUBJECT_LENGTH 100
#define MAX_BODY_LENGTH 1000
#define MAX_RECIPIENTS 10
#define MAX_ATTACHMENTS 5

typedef struct {
    char subject[MAX_SUBJECT_LENGTH + 1];
    char body[MAX_BODY_LENGTH + 1];
    char recipients[MAX_RECIPIENTS][50];
    int num_recipients;
    char attachments[MAX_ATTACHMENTS][100];
    int num_attachments;
    time_t timestamp;
} Email;

void send_email(Email* email) {
    printf("Sending email...\n");
    printf("Subject: %s\n", email->subject);
    printf("Body:\n%s\n", email->body);
    printf("Recipients:\n");
    for (int i = 0; i < email->num_recipients; i++) {
        printf("%s\n", email->recipients[i]);
    }
    printf("Attachments:\n");
    for (int i = 0; i < email->num_attachments; i++) {
        printf("%s\n", email->attachments[i]);
    }
}

int main() {
    Email email;
    email.num_recipients = 0;
    email.num_attachments = 0;

    char input[100];
    while (true) {
        printf("> ");
        fgets(input, sizeof(input), stdin);

        if (strcmp(input, "send") == 0) {
            send_email(&email);
            break;
        } else if (strcmp(input, "to") == 0) {
            char recipient[50];
            printf("Enter recipient email address: ");
            fgets(recipient, sizeof(recipient), stdin);
            strcat(email.recipients[email.num_recipients], recipient);
            email.num_recipients++;
        } else if (strcmp(input, "subject") == 0) {
            printf("Enter email subject: ");
            fgets(email.subject, sizeof(email.subject), stdin);
        } else if (strcmp(input, "body") == 0) {
            printf("Enter email body: ");
            fgets(email.body, sizeof(email.body), stdin);
        } else if (strcmp(input, "attach") == 0) {
            char attachment[100];
            printf("Enter attachment file path: ");
            fgets(attachment, sizeof(attachment), stdin);
            strcat(email.attachments[email.num_attachments], attachment);
            email.num_attachments++;
        }
    }

    return 0;
}