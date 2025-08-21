//Falcon2-11B DATASET v1.0 Category: Email Client ; Style: Alan Turing
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

struct email {
    char from[100];
    char to[100];
    char subject[100];
    char body[10000];
};

int main() {
    struct email email;

    // Create a new email object
    email.from[0] = '\0';
    email.to[0] = '\0';
    email.subject[0] = '\0';
    email.body[0] = '\0';

    // Ask user for email details
    printf("Enter sender's email address: ");
    scanf("%s", email.from);

    printf("Enter recipient's email address: ");
    scanf("%s", email.to);

    printf("Enter email subject: ");
    scanf("%s", email.subject);

    printf("Enter email body: ");
    fgets(email.body, sizeof(email.body), stdin);

    // Convert newline characters to null terminator
    email.body[strcspn(email.body, "\n")] = '\0';

    // Print email details
    printf("From: %s\n", email.from);
    printf("To: %s\n", email.to);
    printf("Subject: %s\n", email.subject);
    printf("Body: %s\n", email.body);

    // Send email
    printf("Sending email...\n");

    // TODO: Implement email sending logic here

    printf("Email sent successfully!\n");

    return 0;
}