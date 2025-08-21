//GPT-4o-mini DATASET v1.0 Category: Email Client ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EMAILS 100
#define EMAIL_LENGTH 256
#define SUBJECT_LENGTH 128
#define BODY_LENGTH 512

typedef struct {
    char sender[EMAIL_LENGTH];
    char recipient[EMAIL_LENGTH];
    char subject[SUBJECT_LENGTH];
    char body[BODY_LENGTH];
    int id;
} Email;

typedef struct {
    Email emails[MAX_EMAILS];
    int count;
} EmailClient;

void initializeEmailClient(EmailClient *client) {
    client->count = 0;
}

void sendEmail(EmailClient *client, const char *sender, const char *recipient, const char *subject, const char *body) {
    if (client->count >= MAX_EMAILS) {
        printf("Email client is full. Cannot send more emails.\n");
        return;
    }
    
    Email *newEmail = &client->emails[client->count];
    strncpy(newEmail->sender, sender, EMAIL_LENGTH);
    strncpy(newEmail->recipient, recipient, EMAIL_LENGTH);
    strncpy(newEmail->subject, subject, SUBJECT_LENGTH);
    strncpy(newEmail->body, body, BODY_LENGTH);
    newEmail->id = client->count;

    client->count++;
    printf("Email sent successfully!\n");
}

void listEmails(EmailClient *client) {
    if (client->count == 0) {
        printf("No emails to display.\n");
        return;
    }

    printf("Listing all emails:\n");
    for (int i = 0; i < client->count; i++) {
        printf("Email ID: %d\n", client->emails[i].id);
        printf("From: %s\n", client->emails[i].sender);
        printf("To: %s\n", client->emails[i].recipient);
        printf("Subject: %s\n", client->emails[i].subject);
        printf("Body: %s\n", client->emails[i].body);
        printf("\n");
    }
}

void readEmail(EmailClient *client, int emailId) {
    if (emailId < 0 || emailId >= client->count) {
        printf("Email ID not found!\n");
        return;
    }

    Email *email = &client->emails[emailId];
    printf("Reading Email ID: %d\n", emailId);
    printf("From: %s\n", email->sender);
    printf("To: %s\n", email->recipient);
    printf("Subject: %s\n", email->subject);
    printf("Body: %s\n", email->body);
}

int main() {
    EmailClient client;
    initializeEmailClient(&client);

    sendEmail(&client, "alice@example.com", "bob@example.com", "Hello Bob", "This is a test email.");
    sendEmail(&client, "carol@example.com", "dave@example.com", "Meeting Reminder", "Don't forget our meeting tomorrow!");

    listEmails(&client);
    
    readEmail(&client, 0);
    readEmail(&client, 1);

    return 0;
}