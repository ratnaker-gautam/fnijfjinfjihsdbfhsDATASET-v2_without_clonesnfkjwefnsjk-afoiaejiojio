//Code Llama-13B DATASET v1.0 Category: Email Client ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_EMAILS 100
#define MAX_SUBJECT_LEN 50
#define MAX_BODY_LEN 100

typedef struct {
    char subject[MAX_SUBJECT_LEN + 1];
    char body[MAX_BODY_LEN + 1];
} Email;

void send_email(Email* email) {
    printf("Sending email...\n");
    printf("Subject: %s\n", email->subject);
    printf("Body: %s\n", email->body);
    printf("Done!\n");
}

int main() {
    Email emails[MAX_EMAILS];
    int num_emails = 0;
    char subject[MAX_SUBJECT_LEN + 1];
    char body[MAX_BODY_LEN + 1];

    while (1) {
        printf("Enter email subject (type 'quit' to exit): ");
        fgets(subject, MAX_SUBJECT_LEN, stdin);
        if (strcmp(subject, "quit") == 0) {
            break;
        }

        printf("Enter email body (type 'quit' to exit): ");
        fgets(body, MAX_BODY_LEN, stdin);
        if (strcmp(body, "quit") == 0) {
            break;
        }

        strcpy(emails[num_emails].subject, subject);
        strcpy(emails[num_emails].body, body);
        num_emails++;
    }

    for (int i = 0; i < num_emails; i++) {
        send_email(&emails[i]);
    }

    return 0;
}