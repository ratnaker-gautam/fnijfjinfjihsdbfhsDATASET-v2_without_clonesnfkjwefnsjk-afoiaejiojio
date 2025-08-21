//Falcon-180B DATASET v1.0 Category: Email Client ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SUBJECT_LENGTH 100
#define MAX_BODY_LENGTH 1000
#define MAX_RECIPIENTS 10
#define MAX_ATTACHMENTS 5

typedef struct recipient {
    char name[50];
    char email[100];
} Recipient;

typedef struct attachment {
    char filename[100];
    char content[1000];
} Attachment;

typedef struct email {
    char from[100];
    char to[MAX_RECIPIENTS][100];
    int num_recipients;
    char subject[MAX_SUBJECT_LENGTH];
    char body[MAX_BODY_LENGTH];
    int num_attachments;
    Attachment attachments[MAX_ATTACHMENTS];
} Email;

void send_email(Email* email) {
    printf("Sending email from %s to %d recipients:\n", email->from, email->num_recipients);
    for (int i = 0; i < email->num_recipients; i++) {
        printf("Recipient %d: %s <%s>\n", i+1, email->to[i], email->to[i]);
    }
    printf("Subject: %s\n", email->subject);
    printf("Body:\n%s", email->body);
    for (int i = 0; i < email->num_attachments; i++) {
        printf("\nAttachment %d:\nFilename: %s\nContent:\n%s", i+1, email->attachments[i].filename, email->attachments[i].content);
    }
}

int main() {
    Email email;
    strcpy(email.from, "sender@example.com");
    strcpy(email.to[0], "recipient1@example.com");
    strcpy(email.to[1], "recipient2@example.com");
    email.num_recipients = 2;
    strcpy(email.subject, "Test Email");
    strcpy(email.body, "Hello, world!");
    email.num_attachments = 1;
    strcpy(email.attachments[0].filename, "attachment.txt");
    strcpy(email.attachments[0].content, "This is a test attachment.");
    send_email(&email);
    return 0;
}