//Falcon-180B DATASET v1.0 Category: Email Client ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_EMAIL_LENGTH 1024
#define MAX_EMAIL_RECIPIENTS 10
#define MAX_SUBJECT_LENGTH 256
#define MAX_BODY_LENGTH 4096

typedef struct email_recipient {
    char name[256];
    char email[256];
} EmailRecipient;

typedef struct email {
    char from[256];
    char to[MAX_EMAIL_RECIPIENTS][256];
    int num_recipients;
    char subject[MAX_SUBJECT_LENGTH];
    char body[MAX_BODY_LENGTH];
} Email;

void send_email(Email *email) {
    // In a post-apocalyptic world, we have no internet or email servers.
    // So we'll just print the email to the console.
    printf("From: %s\n", email->from);
    printf("To: ");
    for (int i = 0; i < email->num_recipients; i++) {
        printf("%s <%s>", email->to[i], email->to[i]);
        if (i < email->num_recipients - 1) {
            printf(", ");
        }
    }
    printf("\nSubject: %s\n", email->subject);
    printf("Body:\n%s\n", email->body);
}

int main() {
    // Initialize the email
    Email email;
    strcpy(email.from, "john@example.com");
    email.num_recipients = 1;
    strcpy(email.to[0], "jane@example.com");
    strcpy(email.subject, "Hello from John");
    strcpy(email.body, "Hi Jane,\n\nThis is a test email from John.\n\nBest regards,\nJohn");

    // Send the email
    send_email(&email);

    return 0;
}