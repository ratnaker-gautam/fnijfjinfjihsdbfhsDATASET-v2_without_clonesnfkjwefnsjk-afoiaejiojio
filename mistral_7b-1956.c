//MISTRAL-7B DATASET v1.0 Category: Mailing list manager ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_SUBSCRIBERS 1000
#define SUBSCRIBER_NAME_LENGTH 50

typedef struct {
    char name[SUBSCRIBER_NAME_LENGTH];
    bool subscribed;
} Subscriber;

void add_subscriber(Subscriber *subscribers, const char *name) {
    for (int i = 0; i < MAX_SUBSCRIBERS && !subscribers[i].subscribed; i++) {
        if (strcmp(subscribers[i].name, "") == 0) {
            strcpy(subscribers[i].name, name);
            subscribers[i].subscribed = true;
            break;
        }
    }
}

bool remove_subscriber(Subscriber *subscribers, const char *name) {
    for (int i = 0; i < MAX_SUBSCRIBERS; i++) {
        if (strcmp(subscribers[i].name, name) == 0 && subscribers[i].subscribed) {
            strcpy(subscribers[i].name, "");
            subscribers[i].subscribed = false;
            return true;
        }
    }
    return false;
}

void print_subscribers(const Subscriber *subscribers, int count) {
    printf("Subscribers:\n");
    for (int i = 0; i < count; i++) {
        if (subscribers[i].subscribed) {
            printf("%s - Subscribed\n", subscribers[i].name);
        } else {
            printf("%s - Unsubscribed\n", subscribers[i].name);
        }
    }
}

int main() {
    Subscriber subscribers[MAX_SUBSCRIBERS];
    for (int i = 0; i < MAX_SUBSCRIBERS; i++) {
        strcpy(subscribers[i].name, "");
        subscribers[i].subscribed = false;
    }

    add_subscriber(subscribers, "John Doe");
    add_subscriber(subscribers, "Jane Smith");
    add_subscriber(subscribers, "Bob Johnson");

    print_subscribers(subscribers, 3);

    remove_subscriber(subscribers, "Jane Smith");

    print_subscribers(subscribers, 3);

    return 0;
}