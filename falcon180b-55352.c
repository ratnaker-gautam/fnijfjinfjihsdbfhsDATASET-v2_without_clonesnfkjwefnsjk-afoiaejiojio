//Falcon-180B DATASET v1.0 Category: Email Client ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LEN 1024
#define MAX_EMAILS 100

typedef struct {
    char name[64];
    char email[64];
    int num_emails;
} User;

typedef struct {
    char subject[128];
    char message[4096];
    User to[MAX_EMAILS];
    int num_recipients;
} Email;

void send_email(User* user, Email* email) {
    printf("Sending email to %s...\n", email->to[0].email);
    printf("Subject: %s\n", email->subject);
    printf("Message:\n%s\n", email->message);
}

void receive_email(User* user, Email* email) {
    printf("Received email from %s:\n", email->to[0].email);
    printf("Subject: %s\n", email->subject);
    printf("Message:\n%s\n", email->message);
}

int main() {
    User user1 = { "Alice", "alice@example.com", 0 };
    User user2 = { "Bob", "bob@example.com", 0 };
    User user3 = { "Charlie", "charlie@example.com", 0 };

    Email email1 = { "Hello, world!", "This is a test email.", { user2 }, 1 };
    Email email2 = { "How are you?", "Just checking in.", { user1, user3 }, 2 };

    send_email(&user1, &email1);
    send_email(&user2, &email2);
    send_email(&user3, &email2);

    receive_email(&user1, &email1);
    receive_email(&user2, &email2);
    receive_email(&user3, &email2);

    return 0;
}