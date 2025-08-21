//GEMINI-pro DATASET v1.0 Category: Mailing list manager ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EMAIL_LENGTH 100
#define MAX_LIST_SIZE 1000

typedef struct subscriber {
    char email[MAX_EMAIL_LENGTH + 1];
    int confirmed;
} subscriber_t;

typedef struct mailing_list {
    subscriber_t subscribers[MAX_LIST_SIZE];
    int num_subscribers;
} mailing_list_t;

mailing_list_t mailing_list;

void add_subscriber(char* email) {
    if (mailing_list.num_subscribers >= MAX_LIST_SIZE) {
        printf("Error: mailing list is full.\n");
        return;
    }

    strcpy(mailing_list.subscribers[mailing_list.num_subscribers].email, email);
    mailing_list.subscribers[mailing_list.num_subscribers].confirmed = 0;
    mailing_list.num_subscribers++;
}

void remove_subscriber(char* email) {
    for (int i = 0; i < mailing_list.num_subscribers; i++) {
        if (strcmp(mailing_list.subscribers[i].email, email) == 0) {
            mailing_list.subscribers[i] = mailing_list.subscribers[mailing_list.num_subscribers - 1];
            mailing_list.num_subscribers--;
            return;
        }
    }

    printf("Error: subscriber not found.\n");
}

void confirm_subscriber(char* email) {
    for (int i = 0; i < mailing_list.num_subscribers; i++) {
        if (strcmp(mailing_list.subscribers[i].email, email) == 0) {
            mailing_list.subscribers[i].confirmed = 1;
            return;
        }
    }

    printf("Error: subscriber not found.\n");
}

void send_email(char* subject, char* body) {
    for (int i = 0; i < mailing_list.num_subscribers; i++) {
        if (mailing_list.subscribers[i].confirmed) {
            printf("Sending email to %s:\n", mailing_list.subscribers[i].email);
            printf("Subject: %s\n", subject);
            printf("Body: %s\n", body);
        }
    }
}

int main() {
    // Initialize the mailing list.
    mailing_list.num_subscribers = 0;

    // Add some subscribers.
    add_subscriber("alice@example.com");
    add_subscriber("bob@example.com");
    add_subscriber("charlie@example.com");

    // Confirm some subscribers.
    confirm_subscriber("alice@example.com");
    confirm_subscriber("bob@example.com");

    // Send an email.
    send_email("Hello, world!", "This is a test email.");

    return 0;
}