//Falcon-180B DATASET v1.0 Category: Email Client ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_EMAIL_LENGTH 1000
#define MAX_SUBJECT_LENGTH 100
#define MAX_BODY_LENGTH 10000
#define MAX_ATTACHMENTS 10
#define MAX_ATTACHMENT_LENGTH 1000

typedef struct {
    char from[MAX_EMAIL_LENGTH];
    char to[MAX_EMAIL_LENGTH];
    char subject[MAX_SUBJECT_LENGTH];
    char body[MAX_BODY_LENGTH];
    int num_attachments;
    char attachments[MAX_ATTACHMENTS][MAX_ATTACHMENT_LENGTH];
} Email;

Email create_email() {
    Email email;
    email.num_attachments = 0;
    return email;
}

void add_attachment(Email* email, char* attachment) {
    if (email->num_attachments >= MAX_ATTACHMENTS) {
        printf("Cannot add more than %d attachments\n", MAX_ATTACHMENTS);
        return;
    }
    strcpy(email->attachments[email->num_attachments], attachment);
    email->num_attachments++;
}

void send_email(Email email) {
    printf("Sending email...\n");
    printf("From: %s\n", email.from);
    printf("To: %s\n", email.to);
    printf("Subject: %s\n", email.subject);
    printf("Attachments:\n");
    for (int i = 0; i < email.num_attachments; i++) {
        printf("- %s\n", email.attachments[i]);
    }
    printf("Body:\n%s\n", email.body);
}

int main() {
    Email email = create_email();

    printf("Enter sender email address: ");
    scanf("%s", email.from);

    printf("Enter recipient email address: ");
    scanf("%s", email.to);

    printf("Enter subject: ");
    scanf("%s", email.subject);

    printf("Enter body:\n");
    fgets(email.body, MAX_BODY_LENGTH, stdin);
    email.body[strcspn(email.body, "\n")] = '\0';

    int choice;
    do {
        printf("Do you want to add an attachment? (y/n): ");
        scanf(" %c", &choice);
        if (choice == 'y' || choice == 'Y') {
            char attachment[MAX_ATTACHMENT_LENGTH];
            printf("Enter attachment path: ");
            scanf("%s", attachment);
            add_attachment(&email, attachment);
        }
    } while (choice == 'y' || choice == 'Y');

    send_email(email);

    return 0;
}