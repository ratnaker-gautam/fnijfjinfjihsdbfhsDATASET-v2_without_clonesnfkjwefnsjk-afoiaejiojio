//GPT-4o-mini DATASET v1.0 Category: Email Client ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EMAIL_LENGTH 256
#define MAX_SUBJECT_LENGTH 128
#define MAX_BODY_LENGTH 512

typedef struct Email {
    char recipient[MAX_EMAIL_LENGTH];
    char subject[MAX_SUBJECT_LENGTH];
    char body[MAX_BODY_LENGTH];
} Email;

typedef struct EmailClient {
    Email inbox[100];
    int inbox_count;
} EmailClient;

void initialize_client(EmailClient* client) {
    client->inbox_count = 0;
}

void compose_email(EmailClient* client, const char* recipient, const char* subject, const char* body) {
    if (client->inbox_count >= 100) {
        printf("Inbox is full! Cannot send more emails.\n");
        return;
    }

    Email new_email;
    strncpy(new_email.recipient, recipient, MAX_EMAIL_LENGTH);
    strncpy(new_email.subject, subject, MAX_SUBJECT_LENGTH);
    strncpy(new_email.body, body, MAX_BODY_LENGTH);

    client->inbox[client->inbox_count] = new_email;
    client->inbox_count++;

    printf("Email composed to %s with subject: %s\n", recipient, subject);
}

void display_inbox(const EmailClient* client) {
    printf("Inbox:\n");
    for (int i = 0; i < client->inbox_count; i++) {
        printf("Email %d:\n", i + 1);
        printf("  To: %s\n", client->inbox[i].recipient);
        printf("  Subject: %s\n", client->inbox[i].subject);
        printf("  Body: %s\n\n", client->inbox[i].body);
    }
}

void delete_email(EmailClient* client, int index) {
    if (index < 0 || index >= client->inbox_count) {
        printf("Invalid index! Cannot delete email.\n");
        return;
    }

    for (int i = index; i < client->inbox_count - 1; i++) {
        client->inbox[i] = client->inbox[i + 1];
    }
    client->inbox_count--;
    printf("Email %d deleted from inbox.\n", index + 1);
}

int main() {
    EmailClient client;
    initialize_client(&client);

    // Composing emails
    compose_email(&client, "alice@example.com", "Meeting Schedule", "Let's schedule a meeting for next week.");
    compose_email(&client, "bob@example.com", "Project Update", "The project is progressing well!");

    // Displaying inbox
    display_inbox(&client);

    // Deleting an email
    delete_email(&client, 0);
    
    // Displaying inbox after deletion
    display_inbox(&client);

    // Attempting to compose an email after deletion
    compose_email(&client, "carol@example.com", "Feedback Request", "Please send your feedback on the report.");

    // Displaying final inbox
    display_inbox(&client);
    
    return 0;
}