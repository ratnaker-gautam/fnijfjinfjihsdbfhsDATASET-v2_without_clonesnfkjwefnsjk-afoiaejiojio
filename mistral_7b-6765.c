//MISTRAL-7B DATASET v1.0 Category: Mailing list manager ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_SUBSCRIBERS 1000

// Structure for storing subscriber details
typedef struct {
    char name[50];
    char email[50];
} Subscriber;

// Global variables
Subscriber subscribers[MAX_SUBSCRIBERS];
int num_subscribers = 0;

// Function to add a subscriber to the list
void add_subscriber(Subscriber new_subscriber) {
    if (num_subscribers < MAX_SUBSCRIBERS) {
        subscribers[num_subscribers++] = new_subscriber;
        printf("Yay! %s (%s) has been added to the mailing list!\n", new_subscriber.name, new_subscriber.email);
    } else {
        printf("Oops! The mailing list is full. Please try again later.\n");
    }
}

// Function to remove a subscriber from the list
void remove_subscriber(char name[50], char email[50]) {
    int i;
    for (i = 0; i < num_subscribers; i++) {
        if (strcmp(subscribers[i].name, name) == 0 && strcmp(subscribers[i].email, email) == 0) {
            for (int j = i; j < num_subscribers - 1; j++) {
                subscribers[j] = subscribers[j + 1];
            }
            num_subscribers--;
            printf("Hurray! %s (%s) has been removed from the mailing list!\n", name, email);
            return;
        }
    }
    printf("Bummer! %s (%s) was not found in the mailing list.\n", name, email);
}

// Function to send a cheerful message to all subscribers
void send_message(char *message) {
    printf("Sending cheerful message to %d subscribers:\n", num_subscribers);
    for (int i = 0; i < num_subscribers; i++) {
        printf("To: %s (%s)\nMessage: %s\n", subscribers[i].name, subscribers[i].email, message);
        // Implement email sending functionality here
    }
}

int main() {
    char name[50], email[50];
    char message[100] = "Hello Sunshine! Just wanted to share some happiness your way.";

    add_subscriber((Subscriber){"Joy", "joy@example.com"});
    add_subscriber((Subscriber){"Smiley", "smiley@example.com"});
    add_subscriber((Subscriber){"Sunshine", "sunshine@example.com"});

    send_message(message);

    remove_subscriber("Joy", "joy@example.com");

    send_message(message);

    return 0;
}