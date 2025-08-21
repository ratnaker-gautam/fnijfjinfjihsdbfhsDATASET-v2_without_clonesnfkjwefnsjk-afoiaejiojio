//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SUBSCRIBERS 100
#define MAX_EMAIL_LENGTH 100
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAIL_LENGTH];
} Subscriber;

Subscriber subscribers[MAX_SUBSCRIBERS];
int num_subscribers = 0;

void add_subscriber(char* name, char* email) {
    if (num_subscribers >= MAX_SUBSCRIBERS) {
        printf("Error: Maximum number of subscribers reached.\n");
        return;
    }

    strcpy(subscribers[num_subscribers].name, name);
    strcpy(subscribers[num_subscribers].email, email);

    num_subscribers++;
}

void remove_subscriber(char* email) {
    int i;

    for (i = 0; i < num_subscribers; i++) {
        if (strcmp(subscribers[i].email, email) == 0) {
            strcpy(subscribers[i].name, "");
            strcpy(subscribers[i].email, "");

            num_subscribers--;

            return;
        }
    }

    printf("Error: Subscriber not found.\n");
}

void send_email(char* subject, char* message, char* email) {
    printf("Sending email to %s...\n", email);
}

void send_emails_to_subscribers(char* subject, char* message) {
    int i;

    for (i = 0; i < num_subscribers; i++) {
        if (strcmp(subscribers[i].email, "")!= 0) {
            send_email(subject, message, subscribers[i].email);
        }
    }
}

int main() {
    add_subscriber("John Doe", "john.doe@example.com");
    add_subscriber("Jane Doe", "jane.doe@example.com");

    send_emails_to_subscribers("Test Email", "This is a test email.");

    remove_subscriber("john.doe@example.com");

    send_emails_to_subscribers("Another Test Email", "This is another test email.");

    return 0;
}