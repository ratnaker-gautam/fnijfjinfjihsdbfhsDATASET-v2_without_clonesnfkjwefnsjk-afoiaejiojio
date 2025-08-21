//GPT-4o-mini DATASET v1.0 Category: Email Client ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EMAILS 5
#define EMAIL_SIZE 256

typedef struct {
    char sender[EMAIL_SIZE];
    char recipient[EMAIL_SIZE];
    char subject[EMAIL_SIZE];
    char body[EMAIL_SIZE * 4];
} Email;

typedef struct {
    Email inbox[MAX_EMAILS];
    int count;
} EmailClient;

// Function prototypes
void sendEmail(EmailClient* client);
void receiveEmail(EmailClient* client);
void displayEmails(EmailClient* client);
void clearBuffer();

int main() {
    EmailClient client = { .count = 0 };
    int choice;

    printf("Welcome to the Silly Email Client 3000!\n");
    printf("Where all your emails are made of jokes!\n");

    while (1) {
        printf("\nChoose an option:\n");
        printf("1. Send an email\n");
        printf("2. Receive emails\n");
        printf("3. Display all emails\n");
        printf("4. Exit (and maybe find a real job)\n");
        printf("Your choice: ");
        scanf("%d", &choice);
        clearBuffer();

        switch (choice) {
            case 1:
                sendEmail(&client);
                break;
            case 2:
                receiveEmail(&client);
                break;
            case 3:
                displayEmails(&client);
                break;
            case 4:
                printf("Thanks for using the Silly Email Client 3000! Remember, laughter is the best email!\n");
                exit(0);
            default:
                printf("Oops! That's not an option. Try clicking your heels three times!\n");
                break;
        }
    }

    return 0;
}

void sendEmail(EmailClient* client) {
    if (client->count >= MAX_EMAILS) {
        printf("Oops! You've hit the maximum email limit. Send less, laugh more!\n");
        return;
    }

    Email email;
    printf("Sending an email...\n");

    printf("Enter the sender's email: ");
    fgets(email.sender, EMAIL_SIZE, stdin);
    strtok(email.sender, "\n"); // Remove newline character

    printf("Enter the recipient's email: ");
    fgets(email.recipient, EMAIL_SIZE, stdin);
    strtok(email.recipient, "\n"); // Remove newline character

    printf("Enter the subject: ");
    fgets(email.subject, EMAIL_SIZE, stdin);
    strtok(email.subject, "\n"); // Remove newline character

    printf("Enter the body of the email (be funny): ");
    fgets(email.body, EMAIL_SIZE * 4, stdin);
    strtok(email.body, "\n"); // Remove newline character

    client->inbox[client->count++] = email;
    printf("Email sent! (Or so we hope!)\n");
}

void receiveEmail(EmailClient* client) {
    if (client->count == 0) {
        printf("No new emails! Maybe your inbox is just shy...\n");
        return;
    }

    printf("Receiving emails... (let's pretend)\n");
    printf("You have %d new emails. So many bytes, so little time!\n", client->count);
}

void displayEmails(EmailClient* client) {
    if (client->count == 0) {
        printf("No emails to display. Maybe check your spam folder?\n");
        return;
    }

    printf("Displaying all emails. Brace yourself, it’s going to be a wild ride!\n");
    for (int i = 0; i < client->count; i++) {
        printf("\nEmail #%d:\n", i + 1);
        printf("Sender: %s\n", client->inbox[i].sender);
        printf("Recipient: %s\n", client->inbox[i].recipient);
        printf("Subject: %s\n", client->inbox[i].subject);
        printf("Body: %s\n", client->inbox[i].body);
        printf("------------------------------------------------\n");
    }
}

void clearBuffer() {
    while (getchar() != '\n'); // Clear the input buffer
}