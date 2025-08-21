//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LEN 100
#define MAX_EMAIL_LEN 100
#define MAX_SUBJECT_LEN 200
#define MAX_BODY_LEN 1000

typedef struct {
    char name[MAX_NAME_LEN];
    char email[MAX_EMAIL_LEN];
} contact;

typedef struct {
    contact* recipient;
    char subject[MAX_SUBJECT_LEN];
    char body[MAX_BODY_LEN];
} message;

void print_contact(contact c) {
    printf("Name: %s\nEmail: %s\n", c.name, c.email);
}

void print_message(message m) {
    printf("Recipient: %s\nSubject: %s\nBody:\n%s\n", m.recipient->name, m.subject, m.body);
}

int main() {
    // Initialize contacts
    contact john = {"John Doe", "john.doe@example.com"};
    contact jane = {"Jane Smith", "jane.smith@example.com"};
    contact bob = {"Bob Johnson", "bob.johnson@example.com"};

    // Initialize messages
    message msg1 = {&john, "Hello, John!", "How are you doing today?"};
    message msg2 = {&jane, "Hi, Jane!", "I hope you're having a great day!"};
    message msg3 = {&bob, "Hey, Bob!", "What's up? Let's grab lunch sometime."};

    // Send messages
    send_message(&msg1);
    send_message(&msg2);
    send_message(&msg3);

    return 0;
}

void send_message(message* m) {
    printf("Sending message to %s:\n", m->recipient->name);
    printf("Subject: %s\n", m->subject);
    printf("Body:\n%s\n", m->body);
}