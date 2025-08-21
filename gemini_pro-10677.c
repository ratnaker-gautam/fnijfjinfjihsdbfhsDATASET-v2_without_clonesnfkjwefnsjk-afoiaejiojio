//GEMINI-pro DATASET v1.0 Category: Email Client ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_SENDERS 10
#define MAX_EMAILS 100
#define MAX_LEN_EMAIL 1000

typedef struct {
    char name[100];
    char email[100];
} sender_t;

typedef struct {
    sender_t sender;
    char subject[100];
    char body[1000];
} email_t;

void compose_email(email_t *email) {
    printf("From: %s <%s>\n", email->sender.name, email->sender.email);
    printf("To: \n");
    printf("Subject: %s\n", email->subject);
    printf("Body:\n%s\n", email->body);
}

void send_email(email_t *email) {
    // Imagine this is actually sending the email
    printf("Sending email...\n");
    sleep(1);
    printf("Email sent!\n");
}

int main() {
    // Let's create an email client with a few example senders and emails

    // Create a list of senders
    sender_t senders[MAX_SENDERS] = {
        {"John Doe", "johndoe@example.com"},
        {"Jane Doe", "janedoe@example.com"},
        {"Mark Smith", "marksmith@example.com"},
        {"Susan Green", "susangreen@example.com"},
        {"David Brown", "davidbrown@example.com"},
        {"Linda Brown", "lindabrown@example.com"},
        {"Charles White", "charleswhite@example.com"},
        {"Sarah Johnson", "sarahjohnson@example.com"},
        {"Michael Jones", "michaeljones@example.com"},
        {"Jessica Miller", "jessicamiller@example.com"},
    };

    // Create a list of emails
    email_t emails[MAX_EMAILS];
    int num_emails = 0;

    // Add some example emails
    email_t email1 = {
        {senders[0].name, senders[0].email},
        "Hello world",
        "This is my first email!"
    };
    emails[num_emails++] = email1;

    email_t email2 = {
        {senders[1].name, senders[1].email},
        "Important update",
        "Please read the attached document for important updates."
    };
    emails[num_emails++] = email2;

    email_t email3 = {
        {senders[2].name, senders[2].email},
        "Meeting reminder",
        "Our meeting is tomorrow at 10am in the conference room."
    };
    emails[num_emails++] = email3;

    // Main loop
    while (1) {
        // Print the main menu
        printf("\n** Welcome to the Email Client **\n");
        printf("1. Compose new email\n");
        printf("2. Send email\n");
        printf("3. List emails\n");
        printf("4. Exit\n");
        printf("> ");

        // Get the user's choice
        int choice;
        scanf("%d", &choice);

        // Handle the user's choice
        switch (choice) {
            case 1:
                // Compose a new email
                email_t new_email;
                printf("Enter sender's name: ");
                scanf("%s", new_email.sender.name);
                printf("Enter sender's email: ");
                scanf("%s", new_email.sender.email);
                printf("Enter subject: ");
                scanf(" %[^\n]%*c", new_email.subject);  // To account for spaces in subject
                printf("Enter body: ");
                scanf(" %[^\n]%*c", new_email.body);  // " " to accept empty body
                emails[num_emails++] = new_email;
                printf("Email composed successfully!\n");
                break;
            case 2:
                // Send an email
                if (num_emails == 0) {
                    printf("No emails to send.\n");
                    break;
                }
                printf("Enter the index of the email you want to send: ");
                int index;
                scanf("%d", &index);
                if (index < 0 || index >= num_emails) {
                    printf("Invalid index.\n");
                    break;
                }
                send_email(&emails[index]);
                break;
            case 3:
                // List emails
                if (num_emails == 0) {
                    printf("No emails to list.\n");
                    break;
                }
                printf("** Emails **\n");
                for (int i = 0; i < num_emails; i++) {
                    printf("%d. ", i + 1);
                    compose_email(&emails[i]);
                    printf("\n");
                }
                break;
            case 4:
                // Exit the program
                printf("Exiting the Email Client. Goodbye!\n");
                return 0;
            default:
                printf("Invalid choice. Please enter a number between 1 and 4.\n");
        }
    }

    return 0;
}