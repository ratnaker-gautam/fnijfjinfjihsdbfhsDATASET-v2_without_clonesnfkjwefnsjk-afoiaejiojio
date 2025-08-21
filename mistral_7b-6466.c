//MISTRAL-7B DATASET v1.0 Category: Mailing list manager ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SUBSCRIBERS 100

typedef struct {
    char name[50];
    char email[50];
} Subscriber;

Subscriber subscribers[MAX_SUBSCRIBERS];
int num_subscribers = 0;

void add_subscriber(const char *name, const char *email) {
    if (num_subscribers >= MAX_SUBSCRIBERS) {
        printf("Mailing list is full.\n");
        return;
    }
    strcpy(subscribers[num_subscribers].name, name);
    strcpy(subscribers[num_subscribers].email, email);
    num_subscribers++;
}

int remove_subscriber(const char *email) {
    for (int i = 0; i < num_subscribers; i++) {
        if (strcmp(subscribers[i].email, email) == 0) {
            for (int j = i; j < num_subscribers - 1; j++) {
                subscribers[j] = subscribers[j + 1];
            }
            num_subscribers--;
            return 1;
        }
    }
    return 0;
}

void send_email(const char *subject, const char *message) {
    for (int i = 0; i < num_subscribers; i++) {
        printf("Sending email to %s (%s) :\n", subscribers[i].name, subscribers[i].email);
        printf("Subject : %s\n", subject);
        printf("Message : %s\n\n", message);
    }
}

void view_subscribers() {
    printf("Subscribers:\n");
    for (int i = 0; i < num_subscribers; i++) {
        printf("%s <%s>\n", subscribers[i].name, subscribers[i].email);
    }
}

int main() {
    const char *name = "John Doe";
    const char *email = "john.doe@example.com";

    add_subscriber(name, email);
    add_subscriber("Jane Doe", "jane.doe@example.com");

    send_email("Greetings", "Hello everyone, this is a test email.");

    view_subscribers();

    remove_subscriber("john.doe@example.com");

    view_subscribers();

    return 0;
}