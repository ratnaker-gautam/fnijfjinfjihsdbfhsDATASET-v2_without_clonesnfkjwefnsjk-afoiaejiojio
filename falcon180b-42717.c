//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SUBSCRIBERS 100
#define MAX_MESSAGE_LENGTH 1000

typedef struct subscriber {
    char name[50];
    char email[100];
} Subscriber;

Subscriber subscribers[MAX_SUBSCRIBERS];
int num_subscribers;

void add_subscriber(char* name, char* email) {
    if (num_subscribers >= MAX_SUBSCRIBERS) {
        printf("Sorry, the maximum number of subscribers has been reached.\n");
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
            memmove(&subscribers[i], &subscribers[i+1], sizeof(Subscriber) * (num_subscribers - i - 1));
            num_subscribers--;
            return;
        }
    }

    printf("Subscriber not found.\n");
}

void send_message(char* subject, char* message) {
    time_t current_time;
    char timestamp[20];

    time(&current_time);
    strftime(timestamp, 20, "%Y-%m-%d %H:%M:%S", localtime(&current_time));

    printf("Sending message with subject: %s\n", subject);
    printf("Message sent at: %s\n", timestamp);
    printf("Message:\n%s\n", message);

    int i;
    for (i = 0; i < num_subscribers; i++) {
        printf("Sending message to %s (%s)\n", subscribers[i].name, subscribers[i].email);
    }
}

int main() {
    add_subscriber("John Doe", "john.doe@example.com");
    add_subscriber("Jane Doe", "jane.doe@example.com");

    send_message("Test Message", "Hello, world!");

    remove_subscriber("john.doe@example.com");

    send_message("Another Test Message", "Goodbye, world!");

    return 0;
}