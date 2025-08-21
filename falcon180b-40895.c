//Falcon-180B DATASET v1.0 Category: Email Client ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_SUBJECT_LENGTH 100
#define MAX_BODY_LENGTH 1000
#define MAX_RECIPIENTS 10
#define MAX_ATTACHMENTS 5

typedef struct {
    char subject[MAX_SUBJECT_LENGTH + 1];
    char body[MAX_BODY_LENGTH + 1];
    char to[MAX_RECIPIENTS][50];
    char cc[MAX_RECIPIENTS][50];
    char bcc[MAX_RECIPIENTS][50];
    char attachments[MAX_ATTACHMENTS][100];
    int num_recipients;
    int num_attachments;
} Email;

void send_email(Email* email) {
    printf("Sending email...\n");
    printf("Subject: %s\n", email->subject);
    printf("To: ");
    for (int i = 0; i < email->num_recipients; i++) {
        printf("%s ", email->to[i]);
    }
    printf("\n");
    printf("CC: ");
    for (int i = 0; i < email->num_recipients; i++) {
        printf("%s ", email->cc[i]);
    }
    printf("\n");
    printf("BCC: ");
    for (int i = 0; i < email->num_recipients; i++) {
        printf("%s ", email->bcc[i]);
    }
    printf("\n");
    printf("Attachments: ");
    for (int i = 0; i < email->num_attachments; i++) {
        printf("%s ", email->attachments[i]);
    }
    printf("\n");
    printf("Body:\n%s\n", email->body);
}

int main() {
    Email email;
    strcpy(email.subject, "Test Email");
    strcpy(email.body, "Hello, World!");
    strcpy(email.to[0], "recipient1@example.com");
    strcpy(email.to[1], "recipient2@example.com");
    email.num_recipients = 2;
    send_email(&email);

    return 0;
}