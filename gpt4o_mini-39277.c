//GPT-4o-mini DATASET v1.0 Category: Email Client ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EMAILS 100
#define MAX_LENGTH 256

typedef struct {
    char recipient[MAX_LENGTH];
    char subject[MAX_LENGTH];
    char body[MAX_LENGTH * 2]; // Allow for longer body text
} Email;

void displayEmail(const Email *email) {
    printf("\n--- Email Preview ---\n");
    printf("To: %s\n", email->recipient);
    printf("Subject: %s\n", email->subject);
    printf("Body: %s\n", email->body);
    printf("---------------------\n");
}

void sendEmail(const Email *email) {
    // Simulating email sending process
    printf("\nSending email...\n");
    printf("Email to %s sent successfully!\n", email->recipient);
}

void clearInputBuffer() {
    while (getchar() != '\n');
}

int main() {
    Email emailList[MAX_EMAILS]; // Array to hold emails
    int emailCount = 0;
    
    printf("Welcome to the Brave Email Client!\n");

    while (emailCount < MAX_EMAILS) {
        Email newEmail;
        
        printf("\nEnter recipient (or type 'exit' to quit): ");
        fgets(newEmail.recipient, MAX_LENGTH, stdin);
        
        // Remove newline character from recipient
        newEmail.recipient[strcspn(newEmail.recipient, "\n")] = 0;

        if (strcmp(newEmail.recipient, "exit") == 0) {
            break;
        }

        printf("Enter subject: ");
        fgets(newEmail.subject, MAX_LENGTH, stdin);
        newEmail.subject[strcspn(newEmail.subject, "\n")] = 0; // Remove newline
        
        printf("Enter body (type 'END' on a new line to finish): \n");
        size_t bodyLen = 0;
        while (1) {
            char buffer[MAX_LENGTH];
            fgets(buffer, MAX_LENGTH, stdin);

            // Check if the user typed 'END'
            if (strcmp(buffer, "END\n") == 0) {
                break;
            }

            // Safe append to email body
            if (bodyLen + strlen(buffer) < sizeof(newEmail.body)) {
                strncat(newEmail.body, buffer, MAX_LENGTH);
                bodyLen += strlen(buffer);
            } else {
                printf("Body is too long, truncating input!\n");
                break;
            }
        }

        displayEmail(&newEmail);
        sendEmail(&newEmail);
        emailList[emailCount++] = newEmail; // Store email in the list

        printf("Email added to the outbox.\n");
    }

    printf("\nExiting Brave Email Client. Goodbye!\n");
    return 0;
}