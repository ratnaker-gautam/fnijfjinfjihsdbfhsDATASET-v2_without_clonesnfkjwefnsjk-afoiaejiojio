//Falcon-180B DATASET v1.0 Category: Email Client ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_EMAIL_LENGTH 1000
#define MAX_SUBJECT_LENGTH 100
#define MAX_RECIPIENTS 10
#define MAX_RECIPIENT_LENGTH 50

typedef struct {
    char email[MAX_EMAIL_LENGTH];
    char subject[MAX_SUBJECT_LENGTH];
    char recipients[MAX_RECIPIENTS][MAX_RECIPIENT_LENGTH];
    int num_recipients;
} Email;

Email create_email() {
    Email email;
    email.num_recipients = 0;
    return email;
}

void add_recipient(Email* email, char* recipient) {
    if (email->num_recipients >= MAX_RECIPIENTS) {
        printf("Error: Maximum number of recipients reached.\n");
        return;
    }
    strcpy(email->recipients[email->num_recipients], recipient);
    email->num_recipients++;
}

int main() {
    Email email = create_email();
    char email_buffer[MAX_EMAIL_LENGTH];
    char subject_buffer[MAX_SUBJECT_LENGTH];
    char recipient_buffer[MAX_RECIPIENT_LENGTH];
    int i;

    printf("Enter email: ");
    fgets(email_buffer, MAX_EMAIL_LENGTH, stdin);
    email.email[0] = '\0';
    for (i = 0; i < strlen(email_buffer); i++) {
        if (isalnum(email_buffer[i])) {
            strncat(email.email, &email_buffer[i], 1);
        }
    }

    printf("Enter subject: ");
    fgets(subject_buffer, MAX_SUBJECT_LENGTH, stdin);
    email.subject[0] = '\0';
    for (i = 0; i < strlen(subject_buffer); i++) {
        if (isalnum(subject_buffer[i])) {
            strncat(email.subject, &subject_buffer[i], 1);
        }
    }

    printf("Enter recipients (one per line):\n");
    while (fgets(recipient_buffer, MAX_RECIPIENT_LENGTH, stdin)!= NULL) {
        add_recipient(&email, recipient_buffer);
    }

    printf("Email: %s\n", email.email);
    printf("Subject: %s\n", email.subject);
    printf("Recipients:\n");
    for (i = 0; i < email.num_recipients; i++) {
        printf("%d. %s\n", i + 1, email.recipients[i]);
    }

    return 0;
}