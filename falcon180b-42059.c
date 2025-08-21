//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SUBSCRIBERS 100
#define MAX_EMAIL_LENGTH 100

typedef struct {
    char email[MAX_EMAIL_LENGTH];
    char name[MAX_EMAIL_LENGTH];
} Subscriber;

Subscriber subscribers[MAX_SUBSCRIBERS];
int num_subscribers = 0;

void add_subscriber(char *email, char *name) {
    if (num_subscribers >= MAX_SUBSCRIBERS) {
        printf("Error: Maximum number of subscribers reached.\n");
        return;
    }

    strcpy(subscribers[num_subscribers].email, email);
    strcpy(subscribers[num_subscribers].name, name);
    num_subscribers++;

    printf("Subscriber added successfully.\n");
}

void remove_subscriber(char *email) {
    int i;

    for (i = 0; i < num_subscribers; i++) {
        if (strcmp(subscribers[i].email, email) == 0) {
            num_subscribers--;

            if (i < num_subscribers) {
                memcpy(&subscribers[i], &subscribers[i+1], sizeof(Subscriber));
            }

            printf("Subscriber removed successfully.\n");
            return;
        }
    }

    printf("Subscriber not found.\n");
}

void send_email(char *email, char *subject, char *message) {
    printf("Sending email to %s...\n", email);
}

void send_emails() {
    int i;

    for (i = 0; i < num_subscribers; i++) {
        send_email(subscribers[i].email, "Test Email", "Hello, this is a test email!");
    }
}

int main() {
    add_subscriber("test@example.com", "Test Subscriber");
    add_subscriber("test2@example.com", "Test Subscriber 2");
    send_emails();

    remove_subscriber("test@example.com");
    send_emails();

    return 0;
}