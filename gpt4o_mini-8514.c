//GPT-4o-mini DATASET v1.0 Category: Email Client ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EMAILS 100
#define EMAIL_LENGTH 256

typedef struct {
    char sender[EMAIL_LENGTH];
    char recipient[EMAIL_LENGTH];
    char subject[EMAIL_LENGTH];
    char body[EMAIL_LENGTH * 4]; // Allow for larger bodies
} Email;

void viewEmails(Email emailList[], int count);
void sendEmail(Email emailList[], int *count);
void clearBuffer();

int main() {
    printf("🌟 Welcome to the Happy Email Client 🌟\n\n");

    Email emailList[MAX_EMAILS];
    int emailCount = 0;
    int choice;

    do {
        printf("Please choose an option:\n");
        printf("1. Send an Email\n");
        printf("2. View Emails\n");
        printf("3. Exit\n");
        printf("Your choice: ");
        scanf("%d", &choice);
        clearBuffer();

        switch (choice) {
            case 1:
                sendEmail(emailList, &emailCount);
                break;
            case 2:
                viewEmails(emailList, emailCount);
                break;
            case 3:
                printf("🌈 Thank you for using the Happy Email Client! Goodbye! 🌈\n");
                break;
            default:
                printf("🚫 Invalid option! Please select again.\n");
                break;
        }
    } while (choice != 3);

    return 0;
}

void sendEmail(Email emailList[], int *count) {
    if (*count >= MAX_EMAILS) {
        printf("🧩 Oops! You can't send more emails. The inbox is full!\n");
        return;
    }

    Email newEmail;

    printf("✉️  Sending Email ✉️ \n");
    printf("Enter sender's email: ");
    fgets(newEmail.sender, EMAIL_LENGTH, stdin);
    strtok(newEmail.sender, "\n"); // Remove newline character

    printf("Enter recipient's email: ");
    fgets(newEmail.recipient, EMAIL_LENGTH, stdin);
    strtok(newEmail.recipient, "\n"); // Remove newline character

    printf("Enter subject: ");
    fgets(newEmail.subject, EMAIL_LENGTH, stdin);
    strtok(newEmail.subject, "\n"); // Remove newline character

    printf("Enter body: ");
    fgets(newEmail.body, EMAIL_LENGTH * 4, stdin);
    strtok(newEmail.body, "\n"); // Remove newline character

    emailList[*count] = newEmail;
    (*count)++;
    printf("🎉 Email successfully sent! 🎉\n\n");
}

void viewEmails(Email emailList[], int count) {
    if (count == 0) {
        printf("📭 No emails to display yet! 📭\n\n");
        return;
    }

    printf("📧 Your Emails 📧\n");
    for (int i = 0; i < count; i++) {
        printf("Email %d:\n", i + 1);
        printf("From: %s\n", emailList[i].sender);
        printf("To: %s\n", emailList[i].recipient);
        printf("Subject: %s\n", emailList[i].subject);
        printf("Body: %s\n", emailList[i].body);
        printf("--------------------\n");
    }
    printf("💌 End of Emails 💌\n\n");
}

void clearBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF); // clear stdin buffer
}