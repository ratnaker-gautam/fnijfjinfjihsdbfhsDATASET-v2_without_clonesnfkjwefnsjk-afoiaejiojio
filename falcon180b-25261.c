//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SUBSCRIBERS 1000 // maximum number of subscribers
#define MAX_EMAIL_LENGTH 100 // maximum length of an email address

typedef struct {
    char email[MAX_EMAIL_LENGTH];
    char name[MAX_EMAIL_LENGTH];
    int subscribed; // 1 if subscribed, 0 if not
} Subscriber;

Subscriber subscribers[MAX_SUBSCRIBERS]; // array of subscribers
int num_subscribers = 0; // number of subscribers

void add_subscriber(char* email, char* name) {
    if (num_subscribers >= MAX_SUBSCRIBERS) {
        printf("Error: Maximum number of subscribers reached.\n");
        return;
    }
    strcpy(subscribers[num_subscribers].email, email);
    strcpy(subscribers[num_subscribers].name, name);
    subscribers[num_subscribers].subscribed = 1;
    num_subscribers++;
}

void remove_subscriber(char* email) {
    int i;
    for (i = 0; i < num_subscribers; i++) {
        if (strcmp(subscribers[i].email, email) == 0) {
            subscribers[i].subscribed = 0;
            break;
        }
    }
}

void print_subscribers() {
    int i;
    for (i = 0; i < num_subscribers; i++) {
        if (subscribers[i].subscribed) {
            printf("%s (%s)\n", subscribers[i].name, subscribers[i].email);
        }
    }
}

int main() {
    add_subscriber("john@example.com", "John Doe");
    add_subscriber("jane@example.com", "Jane Doe");
    print_subscribers();
    remove_subscriber("john@example.com");
    print_subscribers();
    return 0;
}