//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SUBSCRIBERS 1000
#define MAX_EMAIL_LENGTH 100

typedef struct {
    char email[MAX_EMAIL_LENGTH];
    int subscribed;
} Subscriber;

Subscriber subscribers[MAX_SUBSCRIBERS];
int num_subscribers = 0;

void add_subscriber(char* email) {
    for (int i = 0; i < num_subscribers; i++) {
        if (strcmp(email, subscribers[i].email) == 0) {
            return;
        }
    }
    strcpy(subscribers[num_subscribers].email, email);
    subscribers[num_subscribers].subscribed = 1;
    num_subscribers++;
}

void remove_subscriber(char* email) {
    for (int i = 0; i < num_subscribers; i++) {
        if (strcmp(email, subscribers[i].email) == 0) {
            subscribers[i].subscribed = 0;
            return;
        }
    }
}

void send_email(char* subject, char* body, int to_all) {
    for (int i = 0; i < num_subscribers; i++) {
        if (subscribers[i].subscribed && (to_all || strcmp(subject, "unsubscribe")!= 0)) {
            char to[MAX_EMAIL_LENGTH];
            strcpy(to, subscribers[i].email);
            char from[MAX_EMAIL_LENGTH] = "mail@example.com";
            char* args[] = {"/usr/sbin/sendmail", to, from, NULL};
            system("sendmail -t -i");
        }
    }
}

int main() {
    add_subscriber("john@example.com");
    add_subscriber("jane@example.com");
    send_email("hello", "hi there!", 0);
    remove_subscriber("john@example.com");
    send_email("goodbye", "bye bye!", 1);
    return 0;
}