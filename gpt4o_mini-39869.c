//GPT-4o-mini DATASET v1.0 Category: Email Client ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>

#define PORT 8080
#define BUFFER_SIZE 1024
#define MAX_EMAILS 100
#define EMAIL_LENGTH 256

typedef struct {
    char sender[EMAIL_LENGTH];
    char recipient[EMAIL_LENGTH];
    char subject[EMAIL_LENGTH];
    char body[BUFFER_SIZE];
} Email;

typedef struct {
    Email emails[MAX_EMAILS];
    int email_count;
} EmailList;

void initializeEmailList(EmailList *list) {
    list->email_count = 0;
}

void addEmail(EmailList *list, const char *sender, const char *recipient, const char *subject, const char *body) {
    if (list->email_count < MAX_EMAILS) {
        strcpy(list->emails[list->email_count].sender, sender);
        strcpy(list->emails[list->email_count].recipient, recipient);
        strcpy(list->emails[list->email_count].subject, subject);
        strcpy(list->emails[list->email_count].body, body);
        list->email_count++;
    } else {
        printf("Email list is full!\n");
    }
}

void displayEmails(const EmailList *list) {
    for (int i = 0; i < list->email_count; i++) {
        printf("Email %d:\n", i + 1);
        printf("From: %s\n", list->emails[i].sender);
        printf("To: %s\n", list->emails[i].recipient);
        printf("Subject: %s\n", list->emails[i].subject);
        printf("Body: %s\n", list->emails[i].body);
        printf("------------------------------------------------------\n");
    }
}

void sendEmail(const char *recipient, const char *subject, const char *body) {
    // In a real-world scenario, networking code would be here to send an email
    printf("Sending Email...\n");
    printf("To: %s\n", recipient);
    printf("Subject: %s\n", subject);
    printf("Body: %s\n", body);
    printf("Email sent successfully!\n");
}

void receiveEmail(EmailList *list) {
    // Simulate receiving an email for demonstration
    addEmail(list, "example@domain.com", "user@domain.com", "Welcome!", "Welcome to our email service!");
}

int main() {
    EmailList emailList;
    initializeEmailList(&emailList);

    int choice;
    char recipient[EMAIL_LENGTH], subject[EMAIL_LENGTH], body[BUFFER_SIZE];

    while (1) {
        printf("Email Client Menu:\n");
        printf("1. Send Email\n");
        printf("2. Receive Email\n");
        printf("3. Display Emails\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // Consume newline

        switch (choice) {
            case 1:
                printf("Enter recipient's email: ");
                fgets(recipient, EMAIL_LENGTH, stdin);
                recipient[strcspn(recipient, "\n")] = 0; // Remove newline

                printf("Enter subject: ");
                fgets(subject, EMAIL_LENGTH, stdin);
                subject[strcspn(subject, "\n")] = 0;

                printf("Enter email body: ");
                fgets(body, BUFFER_SIZE, stdin);
                body[strcspn(body, "\n")] = 0;

                sendEmail(recipient, subject, body);
                break;

            case 2:
                receiveEmail(&emailList);
                printf("Simulated email received.\n");
                break;

            case 3:
                displayEmails(&emailList);
                break;

            case 4:
                printf("Exiting the email client.\n");
                exit(0);

            default:
                printf("Invalid choice! Please try again.\n");
                break;
        }
        printf("\n");
    }

    return 0;
}