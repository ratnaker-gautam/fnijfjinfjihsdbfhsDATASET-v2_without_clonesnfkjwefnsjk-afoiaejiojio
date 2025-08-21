//GPT-4o-mini DATASET v1.0 Category: Email Client ; Style: recursive
#include <stdio.h>
#include <string.h>

#define MAX_RECIPIENTS 5
#define MAX_MESSAGE_LENGTH 256
#define MAX_EMAIL_LENGTH 100

typedef struct {
    char recipient[MAX_EMAIL_LENGTH];
    char message[MAX_MESSAGE_LENGTH];
} Email;

void sendEmail(Email *email, int email_count);
void inputEmail(Email *email, int depth);
void displayEmails(Email *emails, int email_count);

int main() {
    Email emails[MAX_RECIPIENTS];
    printf("Welcome to the simple C Email Client!\n");

    // Start the recursive email input process
    inputEmail(emails, 0);

    // Display stored emails
    displayEmails(emails, MAX_RECIPIENTS);

    return 0;
}

// Recursive function to input emails
void inputEmail(Email *emails, int depth) {
    if (depth >= MAX_RECIPIENTS) {
        printf("Maximum number of recipients reached.\n");
        return;
    }

    printf("Enter recipient email address (or type 'exit' to finish): ");
    fgets(emails[depth].recipient, MAX_EMAIL_LENGTH, stdin);
    emails[depth].recipient[strcspn(emails[depth].recipient, "\n")] = 0; // remove newline

    if (strcmp(emails[depth].recipient, "exit") == 0) {
        return; // Exit the recursive input process
    }

    printf("Enter your message (max %d characters): ", MAX_MESSAGE_LENGTH);
    fgets(emails[depth].message, MAX_MESSAGE_LENGTH, stdin);
    emails[depth].message[strcspn(emails[depth].message, "\n")] = 0; // remove newline

    // Send the email (for demonstration, you can modify this to actually send)
    sendEmail(&emails[depth], depth + 1);

    // Recursive call for the next email
    inputEmail(emails, depth + 1);
}

// Mock function to "send" the email
void sendEmail(Email *email, int email_count) {
    printf("Sending email #%d to '%s'...\n", email_count + 1, email->recipient);
    printf("Message: %s\n", email->message);
}

// Function to display all stored emails
void displayEmails(Email *emails, int email_count) {
    printf("\nStored Emails:\n");
    for (int i = 0; i < email_count; i++) {
        if (strlen(emails[i].recipient) > 0) {
            printf("Recipient: %s\n", emails[i].recipient);
            printf("Message: %s\n\n", emails[i].message);
        }
    }
}