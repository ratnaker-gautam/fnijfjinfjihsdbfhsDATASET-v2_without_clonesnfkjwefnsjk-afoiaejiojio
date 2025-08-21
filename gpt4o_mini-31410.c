//GPT-4o-mini DATASET v1.0 Category: Email Client ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_EMAILS 100
#define MAX_LEN 256

typedef struct {
    char sender[MAX_LEN];
    char recipient[MAX_LEN];
    char subject[MAX_LEN];
    char body[MAX_LEN * 10];
} Email;

typedef struct {
    Email emails[MAX_EMAILS];
    int count;
} EmailClient;

void initializeEmailClient(EmailClient *client) {
    client->count = 0;
}

void addEmail(EmailClient *client, const char *sender, const char *recipient, const char *subject, const char *body) {
    if (client->count < MAX_EMAILS) {
        strncpy(client->emails[client->count].sender, sender, MAX_LEN);
        strncpy(client->emails[client->count].recipient, recipient, MAX_LEN);
        strncpy(client->emails[client->count].subject, subject, MAX_LEN);
        strncpy(client->emails[client->count].body, body, MAX_LEN * 10);
        client->count++;
    } else {
        printf("Email limit reached! Cannot add more emails.\n");
    }
}

void displayEmail(const Email *email) {
    printf("From: %s\n", email->sender);
    printf("To: %s\n", email->recipient);
    printf("Subject: %s\n", email->subject);
    printf("Body:\n%s\n", email->body);
    printf("--------------------------------------------------\n");
}

void displayAllEmails(const EmailClient *client) {
    printf("\nAll Emails:\n");
    for (int i = 0; i < client->count; i++) {
        printf("Email %d:\n", i + 1);
        displayEmail(&client->emails[i]);
    }
}

void sendEmail(EmailClient *client) {
    char sender[MAX_LEN], recipient[MAX_LEN], subject[MAX_LEN], body[MAX_LEN * 10];
    
    printf("Enter sender's Email: ");
    scanf(" %[^\n]", sender);
    printf("Enter recipient's Email: ");
    scanf(" %[^\n]", recipient);
    printf("Enter subject: ");
    scanf(" %[^\n]", subject);
    printf("Enter body (type 'END' on a new line to finish):\n");
    
    char line[MAX_LEN * 10] = "";
    int i = 0;
    while (1) {
        char temp[MAX_LEN * 10];
        fgets(temp, sizeof(temp), stdin);
        if (strcmp(temp, "END\n") == 0) break;
        strncat(body + i, temp, MAX_LEN * 10);
        i += strlen(temp);
    }
    
    addEmail(client, sender, recipient, subject, body);
    printf("Email sent successfully!\n");
}

void searchEmails(const EmailClient *client) {
    char keyword[MAX_LEN];
    printf("Enter keyword to search: ");
    scanf(" %[^\n]", keyword);

    printf("\nSearch Results:\n");
    for (int i = 0; i < client->count; i++) {
        if (strstr(client->emails[i].subject, keyword) != NULL || 
            strstr(client->emails[i].body, keyword) != NULL) {
            displayEmail(&client->emails[i]);
        }
    }
}

void deleteEmail(EmailClient *client) {
    int index;
    displayAllEmails(client);
    printf("Enter the email number to delete: ");
    scanf("%d", &index);
    
    if (index < 1 || index > client->count) {
        printf("Invalid email number!\n");
        return;
    }

    for (int i = index - 1; i < client->count - 1; i++) {
        client->emails[i] = client->emails[i + 1];
    }
    client->count--;
    printf("Email deleted successfully!\n");
}

int showMenu() {
    int choice;
    printf("\nEmail Client Menu:\n");
    printf("1. Send Email\n");
    printf("2. View All Emails\n");
    printf("3. Search Emails\n");
    printf("4. Delete Email\n");
    printf("5. Exit\n");
    printf("Choose an option: ");
    scanf("%d", &choice);
    return choice;
}

int main() {
    EmailClient client;
    initializeEmailClient(&client);
    
    while (1) {
        int choice = showMenu();
        switch (choice) {
            case 1:
                sendEmail(&client);
                break;
            case 2:
                displayAllEmails(&client);
                break;
            case 3:
                searchEmails(&client);
                break;
            case 4:
                deleteEmail(&client);
                break;
            case 5:
                printf("Exiting the Email Client. Goodbye!\n");
                return 0;
            default:
                printf("Invalid choice! Please choose again.\n");
        }
    }
    
    return 0;
}