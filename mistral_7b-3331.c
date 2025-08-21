//MISTRAL-7B DATASET v1.0 Category: Mailing list manager ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_SUBSCRIBERS 100

typedef struct Subscriber {
    char name[50];
    char email[100];
} Subscriber;

Subscriber subscribers[MAX_SUBSCRIBERS];
int num_subscribers = 0;

void add_subscriber(const char* name, const char* email) {
    if (num_subscribers >= MAX_SUBSCRIBERS) {
        printf("Mailing list is full.\n");
        return;
    }

    strcpy(subscribers[num_subscribers].name, name);
    strcpy(subscribers[num_subscribers].email, email);
    num_subscribers++;
}

void remove_subscriber(int index) {
    if (index < 0 || index >= num_subscribers) {
        printf("Invalid index.\n");
        return;
    }

    num_subscribers--;
    memmove(&subscribers[index], &subscribers[index + 1], sizeof(Subscriber) * (num_subscribers - index));
}

void send_email(const char* subject, const char* message) {
    printf("Subject: %s\n", subject);
    printf("Message:\n%s\n", message);

    for (int i = 0; i < num_subscribers; i++) {
        printf("To: %s <%s>\n", subscribers[i].name, subscribers[i].email);
        // send email code here
    }
}

int main() {
    add_subscriber("John Doe", "johndoe@example.com");
    add_subscriber("Jane Smith", "janesmith@example.com");

    send_email("Hello", "Greetings, dear subscribers!");

    remove_subscriber(1);

    send_email("Goodbye", "This is our last newsletter.");

    return 0;
}