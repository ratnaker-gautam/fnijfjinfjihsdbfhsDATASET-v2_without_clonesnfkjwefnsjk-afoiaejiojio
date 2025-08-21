//GPT-4o-mini DATASET v1.0 Category: Email Client ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_USERS 100
#define MAX_EMAILS 100
#define EMAIL_LENGTH 256
#define USERNAME_LENGTH 32

typedef struct {
    char sender[USERNAME_LENGTH];
    char recipient[USERNAME_LENGTH];
    char subject[EMAIL_LENGTH];
    char body[EMAIL_LENGTH];
} Email;

typedef struct {
    char username[USERNAME_LENGTH];
    Email inbox[MAX_EMAILS];
    int inbox_count;
} User;

User users[MAX_USERS];
int user_count = 0;

void add_user(const char *username) {
    if (user_count < MAX_USERS) {
        strcpy(users[user_count].username, username);
        users[user_count].inbox_count = 0;
        user_count++;
    } else {
        printf("User limit reached!\n");
    }
}

void send_email(const char *sender, const char *recipient, const char *subject, const char *body) {
    for (int i = 0; i < user_count; i++) {
        if (strcmp(users[i].username, recipient) == 0) {
            Email email;
            strcpy(email.sender, sender);
            strcpy(email.recipient, recipient);
            strcpy(email.subject, subject);
            strcpy(email.body, body);

            users[i].inbox[users[i].inbox_count] = email;
            users[i].inbox_count++;
            printf("Email sent from %s to %s\n", sender, recipient);
            return;
        }
    }
    printf("Recipient not found!\n");
}

void read_inbox(const char *username) {
    for (int i = 0; i < user_count; i++) {
        if (strcmp(users[i].username, username) == 0) {
            printf("Inbox for %s:\n", username);
            for (int j = 0; j < users[i].inbox_count; j++) {
                printf("From: %s\nSubject: %s\nBody: %s\n\n",
                       users[i].inbox[j].sender,
                       users[i].inbox[j].subject,
                       users[i].inbox[j].body);
            }
            return;
        }
    }
    printf("User not found!\n");
}

int main() {
    char command[10];
    char username[USERNAME_LENGTH];
    char recipient[USERNAME_LENGTH];
    char subject[EMAIL_LENGTH];
    char body[EMAIL_LENGTH];

    // Initializing sample users
    add_user("alice");
    add_user("bob");

    while (1) {
        printf("Enter command (send/read/exit): ");
        scanf("%s", command);

        if (strcmp(command, "send") == 0) {
            printf("Enter your username: ");
            scanf("%s", username);
            printf("Enter recipient's username: ");
            scanf("%s", recipient);
            printf("Enter email subject: ");
            getchar(); // Clear newline before reading the subject
            fgets(subject, EMAIL_LENGTH, stdin);
            subject[strcspn(subject, "\n")] = 0; // Remove newline
            printf("Enter email body: ");
            fgets(body, EMAIL_LENGTH, stdin);
            body[strcspn(body, "\n")] = 0; // Remove newline

            send_email(username, recipient, subject, body);
        } else if (strcmp(command, "read") == 0) {
            printf("Enter your username: ");
            scanf("%s", username);
            read_inbox(username);
        } else if (strcmp(command, "exit") == 0) {
            printf("Exiting the email client...\n");
            break;
        } else {
            printf("Unknown command\n");
        }
    }

    return 0;
}