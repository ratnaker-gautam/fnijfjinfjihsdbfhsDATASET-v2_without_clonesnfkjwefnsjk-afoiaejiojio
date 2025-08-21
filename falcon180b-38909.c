//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SUBSCRIBERS 100

typedef struct {
    char name[50];
    char email[100];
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

    printf("Subscriber added successfully.\n");
}

void remove_subscriber(char* email) {
    int i;
    for (i = 0; i < num_subscribers; i++) {
        if (strcmp(subscribers[i].email, email) == 0) {
            memmove(&subscribers[i], &subscribers[i+1], sizeof(Subscriber) * (num_subscribers - i - 1));
            num_subscribers--;
            printf("Subscriber removed successfully.\n");
            return;
        }
    }

    printf("Subscriber not found.\n");
}

void send_email(char* subject, char* message) {
    int i;
    for (i = 0; i < num_subscribers; i++) {
        printf("Sending email to %s (%s)...\n", subscribers[i].name, subscribers[i].email);
    }
}

int main() {
    add_subscriber("John Doe", "johndoe@example.com");
    add_subscriber("Jane Doe", "janedoe@example.com");

    send_email("Test Email", "This is a test email.");

    remove_subscriber("johndoe@example.com");

    send_email("Another Test Email", "This is another test email.");

    return 0;
}