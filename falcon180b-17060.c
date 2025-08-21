//Falcon-180B DATASET v1.0 Category: Email Client ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_SUBJECT_LENGTH 256
#define MAX_BODY_LENGTH 1024
#define MAX_RECIPIENTS 10
#define MAX_ATTACHMENTS 5

typedef struct {
    char name[MAX_SUBJECT_LENGTH];
    char email[MAX_SUBJECT_LENGTH];
} recipient;

typedef struct {
    char filename[MAX_SUBJECT_LENGTH];
    char content[MAX_BODY_LENGTH];
} attachment;

typedef struct {
    char subject[MAX_SUBJECT_LENGTH];
    char body[MAX_BODY_LENGTH];
    int num_recipients;
    recipient recipients[MAX_RECIPIENTS];
    int num_attachments;
    attachment attachments[MAX_ATTACHMENTS];
} email;

void send_email(email *email) {
    printf("Sending email:\n");
    printf("Subject: %s\n", email->subject);
    printf("To:");
    for (int i = 0; i < email->num_recipients; i++) {
        printf(" %s <%s>", email->recipients[i].name, email->recipients[i].email);
    }
    printf("\n");
    printf("Body:\n%s", email->body);
    for (int i = 0; i < email->num_attachments; i++) {
        printf("\nAttachment %d:\n%s", i+1, email->attachments[i].content);
    }
}

int main() {
    email email;
    strcpy(email.subject, "Test Email");
    strcpy(email.body, "This is a test email sent using the C Email Client program.");

    // Add recipients
    strcpy(email.recipients[0].name, "John Doe");
    strcpy(email.recipients[0].email, "johndoe@example.com");
    email.num_recipients = 1;

    // Add attachments
    strcpy(email.attachments[0].filename, "image.jpg");
    strcpy(email.attachments[0].content, "This is an image attachment.");
    email.num_attachments = 1;

    send_email(&email);

    return 0;
}