//GPT-4o-mini DATASET v1.0 Category: Email Client ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EMAILS 100
#define MAX_LENGTH 256

typedef struct {
    char sender[MAX_LENGTH];
    char receiver[MAX_LENGTH];
    char subject[MAX_LENGTH];
    char body[1024];
} Email;

Email inbox[MAX_EMAILS];
int inbox_count = 0;

void compose_email() {
    if (inbox_count >= MAX_EMAILS) {
        printf("Inbox is full. Can't compose more emails.\n");
        return;
    }
    
    Email new_email;
    
    printf("Enter your name (Sender): ");
    fgets(new_email.sender, MAX_LENGTH, stdin);
    strtok(new_email.sender, "\n"); // Remove trailing newline
    
    printf("Enter receiver's name: ");
    fgets(new_email.receiver, MAX_LENGTH, stdin);
    strtok(new_email.receiver, "\n");

    printf("Enter subject: ");
    fgets(new_email.subject, MAX_LENGTH, stdin);
    strtok(new_email.subject, "\n");

    printf("Enter the body of the email (end with 'END'): ");
    char temp[1024] = "";
    char line[256];
    while (1) {
        fgets(line, sizeof(line), stdin);
        if (strcmp(line, "END\n") == 0) {
            break;
        }
        strcat(temp, line);
    }
    strncpy(new_email.body, temp, 1024);

    inbox[inbox_count++] = new_email;

    printf("Email successfully composed!\n");
}

void view_inbox() {
    if (inbox_count == 0) {
        printf("Your inbox is empty.\n");
        return;
    }

    printf("You have %d emails in your inbox:\n", inbox_count);
    for (int i = 0; i < inbox_count; i++) {
        printf("\nEmail %d:\n", i + 1);
        printf("From: %s\n", inbox[i].sender);
        printf("To: %s\n", inbox[i].receiver);
        printf("Subject: %s\n", inbox[i].subject);
        printf("Body: \n%s\n", inbox[i].body);
    }
}

void delete_email() {
    if (inbox_count == 0) {
        printf("Your inbox is empty. No emails to delete.\n");
        return;
    }

    int email_number;
    printf("Enter the email number to delete (1 to %d): ", inbox_count);
    scanf("%d", &email_number);
    getchar(); // Consume the newline character

    if (email_number < 1 || email_number > inbox_count) {
        printf("Invalid email number.\n");
        return;
    }

    for (int i = email_number - 1; i < inbox_count - 1; i++) {
        inbox[i] = inbox[i + 1];
    }
    inbox_count--;
    printf("Email deleted successfully.\n");
}

void display_menu() {
    printf("\n--- Peaceful Email Client ---\n");
    printf("1. Compose Email\n");
    printf("2. View Inbox\n");
    printf("3. Delete Email\n");
    printf("4. Exit\n");
}

int main() {
    int choice;

    while (1) {
        display_menu();
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // Consume the newline character

        switch (choice) {
            case 1:
                compose_email();
                break;
            case 2:
                view_inbox();
                break;
            case 3:
                delete_email();
                break;
            case 4:
                printf("Thank you for using the Peaceful Email Client! Have a great day!\n");
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}