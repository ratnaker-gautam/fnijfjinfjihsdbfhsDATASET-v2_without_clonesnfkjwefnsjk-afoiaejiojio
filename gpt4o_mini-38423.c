//GPT-4o-mini DATASET v1.0 Category: Email Client ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EMAILS 100
#define MAX_SUBJECT 100
#define MAX_BODY 1000
#define ADDRESS_LENGTH 50

typedef struct {
    char sender[ADDRESS_LENGTH];
    char receiver[ADDRESS_LENGTH];
    char subject[MAX_SUBJECT];
    char body[MAX_BODY];
} Email;

typedef struct {
    Email emails[MAX_EMAILS];
    int count;
} EmailClient;

void initializeEmailClient(EmailClient *client) {
    client->count = 0;
}

void addEmail(EmailClient *client, const char *sender, const char *receiver, const char *subject, const char *body) {
    if (client->count < MAX_EMAILS) {
        Email *email = &client->emails[client->count++];
        strncpy(email->sender, sender, ADDRESS_LENGTH);
        strncpy(email->receiver, receiver, ADDRESS_LENGTH);
        strncpy(email->subject, subject, MAX_SUBJECT);
        strncpy(email->body, body, MAX_BODY);
        printf("Email added from %s to %s\n", email->sender, email->receiver);
    } else {
        printf("Email limit reached! Cannot add more emails.\n");
    }
}

void displayEmails(const EmailClient *client) {
    if (client->count == 0) {
        printf("No emails to display.\n");
        return;
    }
    
    for (int i = 0; i < client->count; i++) {
        const Email *email = &client->emails[i];
        printf("Email %d:\n", i + 1);
        printf("From: %s\n", email->sender);
        printf("To: %s\n", email->receiver);
        printf("Subject: %s\n", email->subject);
        printf("Body:\n%s\n", email->body);
        printf("---------------\n");
    }
}

void searchEmailsBySender(const EmailClient *client, const char *sender) {
    printf("Searching for emails from %s:\n", sender);
    int found = 0;
    for (int i = 0; i < client->count; i++) {
        if (strcmp(client->emails[i].sender, sender) == 0) {
            found = 1;
            printf("From: %s\n", client->emails[i].sender);
            printf("To: %s\n", client->emails[i].receiver);
            printf("Subject: %s\n", client->emails[i].subject);
            printf("Body:\n%s\n", client->emails[i].body);
            printf("---------------\n");
        }
    }
    if (!found) {
        printf("No emails found from %s.\n", sender);
    }
}

void deleteEmail(EmailClient *client, int index) {
    if (index < 0 || index >= client->count) {
        printf("Invalid index! Cannot delete email.\n");
        return;
    }
    for (int i = index; i < client->count - 1; i++) {
        client->emails[i] = client->emails[i + 1];
    }
    client->count--;
    printf("Email deleted successfully.\n");
}

int main() {
    EmailClient client;
    initializeEmailClient(&client);

    int choice;
    do {
        printf("Email Client Menu:\n");
        printf("1. Add Email\n");
        printf("2. Display Emails\n");
        printf("3. Search Emails by Sender\n");
        printf("4. Delete Email\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar();  // to consume the newline character

        if (choice == 1) {
            char sender[ADDRESS_LENGTH], receiver[ADDRESS_LENGTH];
            char subject[MAX_SUBJECT], body[MAX_BODY];

            printf("Enter sender email address: ");
            fgets(sender, ADDRESS_LENGTH, stdin);
            strtok(sender, "\n");

            printf("Enter receiver email address: ");
            fgets(receiver, ADDRESS_LENGTH, stdin);
            strtok(receiver, "\n");

            printf("Enter subject: ");
            fgets(subject, MAX_SUBJECT, stdin);
            strtok(subject, "\n");

            printf("Enter body: ");
            fgets(body, MAX_BODY, stdin);
            strtok(body, "\n");

            addEmail(&client, sender, receiver, subject, body);
        } else if (choice == 2) {
            displayEmails(&client);
        } else if (choice == 3) {
            char searchSender[ADDRESS_LENGTH];
            printf("Enter sender email to search: ");
            fgets(searchSender, ADDRESS_LENGTH, stdin);
            strtok(searchSender, "\n");
            searchEmailsBySender(&client, searchSender);
        } else if (choice == 4) {
            int index;
            printf("Enter the index of the email to delete (1-%d): ", client.count);
            scanf("%d", &index);
            deleteEmail(&client, index - 1);
        } else if (choice != 5) {
            printf("Invalid choice! Please choose again.\n");
        }
    } while (choice != 5);

    printf("Exiting Email Client. Goodbye!\n");
    return 0;
}