//Falcon-180B DATASET v1.0 Category: Email Client ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_EMAIL_LENGTH 1000
#define MAX_SUBJECT_LENGTH 100
#define MAX_BODY_LENGTH 1000
#define MAX_RECIPIENTS 100
#define MAX_ATTACHMENTS 10

typedef struct {
    char name[MAX_EMAIL_LENGTH];
    char email[MAX_EMAIL_LENGTH];
} recipient;

typedef struct {
    char filename[MAX_EMAIL_LENGTH];
    char content[MAX_ATTACHMENTS][MAX_BODY_LENGTH];
} attachment;

typedef struct {
    char from[MAX_EMAIL_LENGTH];
    char to[MAX_EMAIL_LENGTH];
    char subject[MAX_SUBJECT_LENGTH];
    char body[MAX_BODY_LENGTH];
    int num_recipients;
    recipient recipients[MAX_RECIPIENTS];
    int num_attachments;
    attachment attachments[MAX_ATTACHMENTS];
    time_t timestamp;
} email;

void send_email(email *e) {
    printf("Sending email from %s to %s with subject %s...\n", e->from, e->to, e->subject);
    printf("Body:\n%s\n", e->body);
    for (int i = 0; i < e->num_recipients; i++) {
        printf("Recipient %d: %s <%s>\n", i+1, e->recipients[i].name, e->recipients[i].email);
    }
    for (int i = 0; i < e->num_attachments; i++) {
        printf("Attachment %d: %s\n", i+1, e->attachments[i].filename);
    }
    printf("Sent at %s\n", ctime(&e->timestamp));
}

int main() {
    email e;
    strcpy(e.from, "sender@example.com");
    strcpy(e.to, "recipient@example.com");
    strcpy(e.subject, "Test Email");
    strcpy(e.body, "Hello, world!");
    e.num_recipients = 1;
    strcpy(e.recipients[0].name, "Recipient Name");
    strcpy(e.recipients[0].email, "recipient@example.com");
    e.num_attachments = 1;
    strcpy(e.attachments[0].filename, "attachment.txt");
    strcpy(e.attachments[0].content, "This is an attachment.");
    time(&e.timestamp);

    send_email(&e);

    return 0;
}