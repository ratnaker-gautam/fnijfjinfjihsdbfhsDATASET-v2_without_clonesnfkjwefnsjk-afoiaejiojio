//Falcon-180B DATASET v1.0 Category: Email Client ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_EMAILS 100
#define MAX_RECIPIENTS 50
#define MAX_SUBJECT_LENGTH 100
#define MAX_BODY_LENGTH 1000

typedef struct Email {
    char subject[MAX_SUBJECT_LENGTH];
    char body[MAX_BODY_LENGTH];
    time_t timestamp;
} Email;

typedef struct Recipient {
    char name[50];
    char email[100];
} Recipient;

typedef struct EmailClient {
    Email emails[MAX_EMAILS];
    int num_emails;
    Recipient recipients[MAX_RECIPIENTS];
    int num_recipients;
} EmailClient;

void initEmailClient(EmailClient* client) {
    client->num_emails = 0;
    client->num_recipients = 0;
}

void addEmail(EmailClient* client, const char* subject, const char* body) {
    if (client->num_emails >= MAX_EMAILS) {
        printf("Error: Maximum number of emails reached.\n");
        return;
    }

    Email email;
    strncpy(email.subject, subject, MAX_SUBJECT_LENGTH);
    strncpy(email.body, body, MAX_BODY_LENGTH);
    email.timestamp = time(NULL);

    client->emails[client->num_emails++] = email;
}

void addRecipient(EmailClient* client, const char* name, const char* email) {
    if (client->num_recipients >= MAX_RECIPIENTS) {
        printf("Error: Maximum number of recipients reached.\n");
        return;
    }

    Recipient recipient;
    strncpy(recipient.name, name, 50);
    strncpy(recipient.email, email, 100);

    client->recipients[client->num_recipients++] = recipient;
}

void sendEmails(EmailClient* client) {
    for (int i = 0; i < client->num_emails; i++) {
        Email email = client->emails[i];
        printf("Sending email with subject \"%s\" and body:\n%s\n", email.subject, email.body);

        for (int j = 0; j < client->num_recipients; j++) {
            Recipient recipient = client->recipients[j];
            printf("Sending email to %s <%s>\n", recipient.name, recipient.email);
        }
    }
}

int main() {
    EmailClient client;
    initEmailClient(&client);

    addEmail(&client, "Hello, World!", "This is a test email.");
    addRecipient(&client, "John Doe", "john@example.com");
    addRecipient(&client, "Jane Doe", "jane@example.com");

    sendEmails(&client);

    return 0;
}