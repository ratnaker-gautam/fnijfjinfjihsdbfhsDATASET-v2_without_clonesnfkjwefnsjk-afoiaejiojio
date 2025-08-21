//MISTRAL-7B DATASET v1.0 Category: Mailing list manager ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_SUBSCRIBERS 1000

typedef struct {
    char name[50];
    char email[100];
} Subscriber;

Subscriber subscribers[MAX_SUBSCRIBERS];
int num_subscribers = 0;

void add_subscriber(const char *name, const char *email) {
    if (num_subscribers >= MAX_SUBSCRIBERS) {
        printf("Mail list is full.\n");
        return;
    }
    strcpy(subscribers[num_subscribers].name, name);
    strcpy(subscribers[num_subscribers].email, email);
    num_subscribers++;
}

void remove_subscriber(const char *email) {
    int i;
    for (i = 0; i < num_subscribers; i++) {
        if (strcmp(subscribers[i].email, email) == 0) {
            memmove(&subscribers[i], &subscribers[i + 1], (num_subscribers - i - 1) * sizeof(Subscriber));
            num_subscribers--;
            i--;
            break;
        }
    }
}

void send_email(const char *subject, const char *message) {
    int i;
    printf("Subject: %s\n", subject);
    printf("Message:\n%s\n", message);
    for (i = 0; i < num_subscribers; i++) {
        printf("Sending email to %s (%s)\n", subscribers[i].name, subscribers[i].email);
        // Add your email sending logic here
    }
}

int main() {
    char name[50];
    char email[100];
    char subject[100];
    char message[200];

    add_subscriber("John Doe", "john.doe@example.com");
    add_subscriber("Jane Doe", "jane.doe@example.com");

    printf("Current number of subscribers: %d\n", num_subscribers);

    strcpy(name, "Remove subscriber");
    strcpy(email, "remove.subscriber@example.com");
    remove_subscriber(email);
    printf("Current number of subscribers: %d\n", num_subscribers);

    strcpy(subject, "Important Update");
    strcpy(message, "There is an important update to our software. Please download it from our website.");
    send_email(subject, message);

    return 0;
}