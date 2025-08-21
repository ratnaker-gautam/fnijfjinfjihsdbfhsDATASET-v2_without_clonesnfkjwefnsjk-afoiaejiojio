//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SUBSCRIBERS 1000
#define MAX_EMAIL_LENGTH 50
#define MAX_NAME_LENGTH 50

typedef struct {
    char email[MAX_EMAIL_LENGTH];
    char name[MAX_NAME_LENGTH];
} Subscriber;

Subscriber subscribers[MAX_SUBSCRIBERS];
int num_subscribers = 0;

void add_subscriber(char* email, char* name) {
    if (num_subscribers >= MAX_SUBSCRIBERS) {
        printf("Error: maximum number of subscribers reached.\n");
        return;
    }

    strcpy(subscribers[num_subscribers].email, email);
    strcpy(subscribers[num_subscribers].name, name);
    num_subscribers++;
}

void remove_subscriber(char* email) {
    int i;
    for (i = 0; i < num_subscribers; i++) {
        if (strcmp(subscribers[i].email, email) == 0) {
            memmove(&subscribers[i], &subscribers[i+1], sizeof(Subscriber) * (num_subscribers - i - 1));
            num_subscribers--;
            break;
        }
    }
}

void send_email(char* email, char* subject, char* message) {
    printf("Sending email to %s with subject '%s'...\n", email, subject);
}

void send_emails_to_subscribers(char* subject, char* message) {
    int i;
    for (i = 0; i < num_subscribers; i++) {
        send_email(subscribers[i].email, subject, message);
    }
}

int main() {
    add_subscriber("john@example.com", "John Doe");
    add_subscriber("jane@example.com", "Jane Doe");

    send_emails_to_subscribers("Test email", "Hello, this is a test email!");

    remove_subscriber("john@example.com");

    send_emails_to_subscribers("Another test email", "Hello again, this is another test email!");

    return 0;
}