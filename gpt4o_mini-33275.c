//GPT-4o-mini DATASET v1.0 Category: Email Client ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EMAILS 100
#define EMAIL_CONTENT_SIZE 1024
#define EMAIL_SUBJECT_SIZE 256
#define EMAIL_SENDER_SIZE 100
#define EMAIL_RECEIVER_SIZE 100

typedef struct {
    char subject[EMAIL_SUBJECT_SIZE];
    char sender[EMAIL_SENDER_SIZE];
    char receiver[EMAIL_RECEIVER_SIZE];
    char content[EMAIL_CONTENT_SIZE];
} Email;

Email emails[MAX_EMAILS];
int email_count = 0;

void load_emails() {
    FILE *file = fopen("emails.txt", "r");
    if (file) {
        while (fscanf(file, "%[^\n]\n%[^\n]\n%[^\n]\n%[^\n]\n", 
                      emails[email_count].subject,
                      emails[email_count].sender,
                      emails[email_count].receiver,
                      emails[email_count].content) != EOF) {
            email_count++;
        }
        fclose(file);
    }
}

void save_email(Email email) {
    FILE *file = fopen("emails.txt", "a");
    if (file) {
        fprintf(file, "%s\n%s\n%s\n%s\n", 
                email.subject, 
                email.sender, 
                email.receiver, 
                email.content);
        fclose(file);
    }
}

void list_emails() {
    for (int i = 0; i < email_count; i++) {
        printf("Email #%d\n", i + 1);
        printf("Subject: %s\n", emails[i].subject);
        printf("From: %s\n", emails[i].sender);
        printf("To: %s\n", emails[i].receiver);
        printf("Content: %s\n\n", emails[i].content);
    }
}

void send_email() {
    Email email;
    printf("Enter subject: ");
    fgets(email.subject, EMAIL_SUBJECT_SIZE, stdin);
    email.subject[strcspn(email.subject, "\n")] = 0; // Remove newline

    printf("Enter sender: ");
    fgets(email.sender, EMAIL_SENDER_SIZE, stdin);
    email.sender[strcspn(email.sender, "\n")] = 0;

    printf("Enter receiver: ");
    fgets(email.receiver, EMAIL_RECEIVER_SIZE, stdin);
    email.receiver[strcspn(email.receiver, "\n")] = 0;

    printf("Enter content: ");
    fgets(email.content, EMAIL_CONTENT_SIZE, stdin);
    email.content[strcspn(email.content, "\n")] = 0;
    
    save_email(email);
    printf("Email sent successfully!\n");
}

void show_menu() {
    printf("Welcome to the C Email Client\n");
    printf("1. Send Email\n");
    printf("2. List Emails\n");
    printf("3. Exit\n");
    printf("Choose an option: ");
}

int main() {
    load_emails();

    while (1) {
        show_menu();
        int option;
        scanf("%d", &option);
        getchar(); // To consume newline character after the number input

        switch (option) {
            case 1:
                send_email();
                break;
            case 2:
                list_emails();
                break;
            case 3:
                printf("Exiting...\n");
                return 0;
            default:
                printf("Invalid option. Please try again.\n");
                break;
        }
    }
    return 0;
}