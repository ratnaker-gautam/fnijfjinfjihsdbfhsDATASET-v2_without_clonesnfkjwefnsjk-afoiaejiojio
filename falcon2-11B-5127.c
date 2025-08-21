//Falcon2-11B DATASET v1.0 Category: Email Client ; Style: detailed
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_EMAIL_LENGTH 1000

int main() {
    char email[MAX_EMAIL_LENGTH];
    char from[MAX_EMAIL_LENGTH];
    char to[MAX_EMAIL_LENGTH];
    char subject[MAX_EMAIL_LENGTH];
    char message[MAX_EMAIL_LENGTH];

    printf("Enter email address: ");
    fgets(email, MAX_EMAIL_LENGTH, stdin);

    // Remove newline character from input
    email[strcspn(email, "\n")] = '\0';

    printf("Enter from address: ");
    fgets(from, MAX_EMAIL_LENGTH, stdin);

    // Remove newline character from input
    from[strcspn(from, "\n")] = '\0';

    printf("Enter to address: ");
    fgets(to, MAX_EMAIL_LENGTH, stdin);

    // Remove newline character from input
    to[strcspn(to, "\n")] = '\0';

    printf("Enter subject: ");
    fgets(subject, MAX_EMAIL_LENGTH, stdin);

    // Remove newline character from input
    subject[strcspn(subject, "\n")] = '\0';

    printf("Enter message: ");
    fgets(message, MAX_EMAIL_LENGTH, stdin);

    // Remove newline character from input
    message[strcspn(message, "\n")] = '\0';

    // Send email
    printf("Sending email...\n");

    // Code to send email goes here

    printf("Email sent!\n");

    return 0;
}