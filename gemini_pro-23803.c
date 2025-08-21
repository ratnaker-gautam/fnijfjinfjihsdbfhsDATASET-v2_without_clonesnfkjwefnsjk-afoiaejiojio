//GEMINI-pro DATASET v1.0 Category: Email Client ; Style: retro
// Text-based Retro Email Client in C

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Email Structure
typedef struct Email {
    char sender[50];
    char receiver[50];
    char subject[50];
    char body[256];
} Email;

// Function to send an email
void sendEmail(Email *email) {
    printf("Sending email:\n");
    printf("From: %s\n", email->sender);
    printf("To: %s\n", email->receiver);
    printf("Subject: %s\n", email->subject);
    printf("\nBody:\n%s\n", email->body);
}

// Function to read an email from stdin
Email readEmail() {
    Email email;
    printf("Enter sender: ");
    scanf("%s", email.sender);
    printf("Enter receiver: ");
    scanf("%s", email.receiver);
    printf("Enter subject: ");
    scanf("%s", email.subject);
    printf("Enter body:\n");
    fgets(email.body, sizeof(email.body), stdin);
    return email;
}

// Main function
int main() {
    printf("Welcome to the Retro Email Client!\n");
    printf("Enter 's' to send an email, or 'q' to quit: ");
    char choice;
    scanf(" %c", &choice);

    while (choice != 'q') {
        switch (choice) {
        case 's':
            Email email = readEmail();
            sendEmail(&email);
            break;
        default:
            printf("Invalid choice. Please enter 's' to send an email, or 'q' to quit: ");
            scanf(" %c", &choice);
            break;
        }
    }

    printf("Goodbye!\n");
    return 0;
}