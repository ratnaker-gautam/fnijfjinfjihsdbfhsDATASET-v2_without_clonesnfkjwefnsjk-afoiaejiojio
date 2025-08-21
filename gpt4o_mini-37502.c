//GPT-4o-mini DATASET v1.0 Category: Email Client ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EMAILS 100
#define EMAIL_LENGTH 256

typedef struct {
    char sender[EMAIL_LENGTH];
    char receiver[EMAIL_LENGTH];
    char subject[EMAIL_LENGTH];
    char body[EMAIL_LENGTH];
} Email;

typedef struct {
    Email inbox[MAX_EMAILS];
    Email outbox[MAX_EMAILS];
    int inbox_count;
    int outbox_count;
} EmailClient;

void initialize_client(EmailClient *client) {
    client->inbox_count = 0;
    client->outbox_count = 0;
}

void send_email(EmailClient *client, const char *sender, const char *receiver, const char *subject, const char *body) {
    if (client->outbox_count >= MAX_EMAILS) {
        printf("Outbox is full!\n");
        return;
    }
    
    Email *email = &client->outbox[client->outbox_count++];
    strncpy(email->sender, sender, EMAIL_LENGTH);
    strncpy(email->receiver, receiver, EMAIL_LENGTH);
    strncpy(email->subject, subject, EMAIL_LENGTH);
    strncpy(email->body, body, EMAIL_LENGTH);
    printf("Email sent from %s to %s\n", sender, receiver);
}

void receive_email(EmailClient *client, const char *sender, const char *receiver, const char *subject, const char *body) {
    if (client->inbox_count >= MAX_EMAILS) {
        printf("Inbox is full!\n");
        return;
    }
    
    Email *email = &client->inbox[client->inbox_count++];
    strncpy(email->sender, sender, EMAIL_LENGTH);
    strncpy(email->receiver, receiver, EMAIL_LENGTH);
    strncpy(email->subject, subject, EMAIL_LENGTH);
    strncpy(email->body, body, EMAIL_LENGTH);
    printf("Email received from %s to %s\n", sender, receiver);
}

void view_inbox(EmailClient *client) {
    if (client->inbox_count == 0) {
        printf("Inbox is empty.\n");
        return;
    }
    printf("Inbox:\n");
    for (int i = 0; i < client->inbox_count; i++) {
        Email *email = &client->inbox[i];
        printf("From: %s\nTo: %s\nSubject: %s\nBody: %s\n\n", email->sender, email->receiver, email->subject, email->body);
    }
}

void view_outbox(EmailClient *client) {
    if (client->outbox_count == 0) {
        printf("Outbox is empty.\n");
        return;
    }
    printf("Outbox:\n");
    for (int i = 0; i < client->outbox_count; i++) {
        Email *email = &client->outbox[i];
        printf("From: %s\nTo: %s\nSubject: %s\nBody: %s\n\n", email->sender, email->receiver, email->subject, email->body);
    }
}

void show_statistics(EmailClient *client) {
    printf("Statistics:\n");
    printf("Total Sent Emails: %d\n", client->outbox_count);
    printf("Total Received Emails: %d\n", client->inbox_count);
}

int main() {
    EmailClient client;
    initialize_client(&client);

    send_email(&client, "alice@example.com", "bob@example.com", "Hello Bob", "How are you?");
    send_email(&client, "carol@example.com", "dave@example.com", "Greetings Dave", "Nice to meet you.");
    
    receive_email(&client, "eve@example.com", "alice@example.com", "Re: Hello Alice", "I'm fine, thanks!");
    receive_email(&client, "frank@example.com", "carol@example.com", "Re: Greetings Carol", "Good to see you too.");

    view_inbox(&client);
    view_outbox(&client);
    
    show_statistics(&client);
    
    return 0;
}