//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SUBSCRIBERS 1000
#define MAX_NAME_LENGTH 50
#define MAX_EMAIL_LENGTH 100
#define MAX_MESSAGE_LENGTH 1000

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

void send_message(char* message) {
    int i;

    printf("Sending message to %d subscribers:\n", num_subscribers);
    for (i = 0; i < num_subscribers; i++) {
        if (subscribers[i].name[0]!= '\0') {
            printf("  %s <%s>\n", subscribers[i].name, subscribers[i].email);
        }
    }
}

int main() {
    add_subscriber("John Doe", "john.doe@example.com");
    add_subscriber("Jane Doe", "jane.doe@example.com");

    send_message("Hello, World!");

    remove_subscriber("john.doe@example.com");

    send_message("Goodbye, John!");

    return 0;
}