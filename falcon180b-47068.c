//Falcon-180B DATASET v1.0 Category: Email Client ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_EMAIL_LENGTH 1000
#define MAX_SUBJECT_LENGTH 100
#define MAX_RECIPIENTS 100
#define MAX_RECIPIENT_LENGTH 100

typedef struct {
    char name[MAX_RECIPIENT_LENGTH];
    char email[MAX_EMAIL_LENGTH];
} Recipient;

typedef struct {
    char from[MAX_EMAIL_LENGTH];
    char to[MAX_EMAIL_LENGTH];
    char subject[MAX_SUBJECT_LENGTH];
    char body[MAX_EMAIL_LENGTH];
    int num_recipients;
    Recipient recipients[MAX_RECIPIENTS];
} Email;

int main(void) {
    Email email;
    char input[MAX_EMAIL_LENGTH];

    printf("Enter your email address: ");
    fgets(input, MAX_EMAIL_LENGTH, stdin);
    strcpy(email.from, input);

    printf("Enter the recipient's email address: ");
    fgets(input, MAX_EMAIL_LENGTH, stdin);
    strcpy(email.to, input);

    printf("Enter the subject: ");
    fgets(input, MAX_SUBJECT_LENGTH, stdin);
    strcpy(email.subject, input);

    printf("Enter the body of the email: ");
    fgets(email.body, MAX_EMAIL_LENGTH, stdin);

    int num_recipients = 0;
    char recipient_name[MAX_RECIPIENT_LENGTH];
    char recipient_email[MAX_EMAIL_LENGTH];

    while (num_recipients < MAX_RECIPIENTS) {
        printf("Enter the name and email address of a recipient (or press enter to finish): ");
        fgets(input, MAX_EMAIL_LENGTH, stdin);

        if (input[0]!= '\n') {
            strcpy(recipient_name, input);
            strcpy(recipient_email, "");

            while (recipient_email[0] == '\0' || recipient_email[strcspn(recipient_email, "@")] == '\0') {
                printf("Invalid email address. Please enter a valid email address: ");
                fgets(input, MAX_EMAIL_LENGTH, stdin);
                strcpy(recipient_email, input);
            }

            strcpy(email.recipients[num_recipients].name, recipient_name);
            strcpy(email.recipients[num_recipients].email, recipient_email);

            num_recipients++;
        } else {
            break;
        }
    }

    email.num_recipients = num_recipients;

    printf("To: %s\n", email.to);
    printf("From: %s\n", email.from);
    printf("Subject: %s\n", email.subject);
    printf("Body:\n%s\n", email.body);

    for (int i = 0; i < num_recipients; i++) {
        printf("Recipient %d:\nName: %s\nEmail: %s\n", i + 1, email.recipients[i].name, email.recipients[i].email);
    }

    return 0;
}