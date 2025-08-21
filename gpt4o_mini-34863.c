//GPT-4o-mini DATASET v1.0 Category: Email Client ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EMAILS 100
#define MAX_SUBJECT 100
#define MAX_BODY 500
#define MAX_ADDRESS 100
#define EMAIL_DATABASE "emails.txt"

typedef struct {
    char sender[MAX_ADDRESS];
    char receiver[MAX_ADDRESS];
    char subject[MAX_SUBJECT];
    char body[MAX_BODY];
} Email;

typedef struct {
    Email emails[MAX_EMAILS];
    int count;
} EmailClient;

// Function to initialize the email client
void initialize(EmailClient *client) {
    client->count = 0;
}

// Function to add an email to the client
int send_email(EmailClient *client, const char *sender, const char *receiver, const char *subject, const char *body) {
    if (client->count >= MAX_EMAILS) {
        return -1; // Overflow
    }
    strcpy(client->emails[client->count].sender, sender);
    strcpy(client->emails[client->count].receiver, receiver);
    strcpy(client->emails[client->count].subject, subject);
    strcpy(client->emails[client->count].body, body);
    client->count++;

    return 0; // Success
}

// Function to show all emails
void view_emails(const EmailClient *client) {
    for (int i = 0; i < client->count; i++) {
        printf("Email %d:\n", i + 1);
        printf("From: %s\n", client->emails[i].sender);
        printf("To: %s\n", client->emails[i].receiver);
        printf("Subject: %s\n", client->emails[i].subject);
        printf("Body: \n%s\n", client->emails[i].body);
        printf("-------------------\n");
    }
}

// Function to save emails to a file
void save_emails(const EmailClient *client) {
    FILE *file = fopen(EMAIL_DATABASE, "w");
    if (file == NULL) {
        perror("Could not open file for writing");
        return;
    }
    for (int i = 0; i < client->count; i++) {
        fprintf(file, "From: %s\n", client->emails[i].sender);
        fprintf(file, "To: %s\n", client->emails[i].receiver);
        fprintf(file, "Subject: %s\n", client->emails[i].subject);
        fprintf(file, "Body: \n%s\n", client->emails[i].body);
        fprintf(file, "-------------------\n");
    }
    fclose(file);
}

// Function to load emails from a file
void load_emails(EmailClient *client) {
    FILE *file = fopen(EMAIL_DATABASE, "r");
    if (file == NULL) {
        perror("Could not open file for reading");
        return;
    }
    
    while (fscanf(file, "From: %s\nTo: %s\nSubject: %s\nBody: \n%[^\n]\n-------------------\n",
                  client->emails[client->count].sender,
                  client->emails[client->count].receiver,
                  client->emails[client->count].subject,
                  client->emails[client->count].body) != EOF) {
        client->count++;
    }
    fclose(file);
}

// Function to display menu options
void display_menu() {
    printf("Email Client Menu:\n");
    printf("1. Send Email\n");
    printf("2. View Emails\n");
    printf("3. Save Emails\n");
    printf("4. Load Emails\n");
    printf("5. Exit\n");
}

int main() {
    EmailClient client;
    initialize(&client);

    int choice = 0;
    while (choice != 5) {
        display_menu();
        printf("Choose an option: ");
        scanf("%d", &choice);
        getchar(); // Consume the newline character

        switch (choice) {
            case 1: {
                char sender[MAX_ADDRESS], receiver[MAX_ADDRESS], subject[MAX_SUBJECT], body[MAX_BODY];
                
                printf("Enter sender's email: ");
                fgets(sender, MAX_ADDRESS, stdin);
                sender[strcspn(sender, "\n")] = 0; // Remove newline

                printf("Enter receiver's email: ");
                fgets(receiver, MAX_ADDRESS, stdin);
                receiver[strcspn(receiver, "\n")] = 0; // Remove newline

                printf("Enter subject: ");
                fgets(subject, MAX_SUBJECT, stdin);
                subject[strcspn(subject, "\n")] = 0; // Remove newline

                printf("Enter body: ");
                fgets(body, MAX_BODY, stdin);
                body[strcspn(body, "\n")] = 0; // Remove newline

                if (send_email(&client, sender, receiver, subject, body) == 0) {
                    printf("Email sent successfully!\n");
                } else {
                    printf("Failed to send email. Limit reached!\n");
                }
                break;
            }
            case 2:
                view_emails(&client);
                break;
            case 3:
                save_emails(&client);
                printf("Emails saved successfully!\n");
                break;
            case 4:
                load_emails(&client);
                printf("Emails loaded successfully!\n");
                break;
            case 5:
                printf("Exiting email client.\n");
                break;
            default:
                printf("Invalid choice. Try again.\n");
        }
    }

    return 0;
}