//Code Llama-13B DATASET v1.0 Category: Email Client ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EMAILS 100
#define MAX_SUBJECT_LEN 100
#define MAX_BODY_LEN 1000

struct Email {
    char subject[MAX_SUBJECT_LEN];
    char body[MAX_BODY_LEN];
    int sender_id;
    int receiver_id;
};

struct EmailClient {
    struct Email emails[MAX_EMAILS];
    int num_emails;
};

void add_email(struct EmailClient *client, const char *subject, const char *body, int sender_id, int receiver_id) {
    if (client->num_emails < MAX_EMAILS) {
        struct Email email = {
            .subject = subject,
            .body = body,
            .sender_id = sender_id,
            .receiver_id = receiver_id,
        };
        client->emails[client->num_emails] = email;
        client->num_emails++;
    } else {
        printf("Error: Maximum number of emails reached.\n");
    }
}

void send_email(struct EmailClient *client, int email_id) {
    if (email_id < client->num_emails) {
        struct Email email = client->emails[email_id];
        printf("Sending email...\n");
        printf("Subject: %s\n", email.subject);
        printf("Body: %s\n", email.body);
        printf("Sender: %d\n", email.sender_id);
        printf("Receiver: %d\n", email.receiver_id);
    } else {
        printf("Error: Email %d does not exist.\n", email_id);
    }
}

int main() {
    struct EmailClient client = {
        .num_emails = 0,
    };

    add_email(&client, "Hello", "Hello, world!", 1, 2);
    send_email(&client, 0);

    return 0;
}