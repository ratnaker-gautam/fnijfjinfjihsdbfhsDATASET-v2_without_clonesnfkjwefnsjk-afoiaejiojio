//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EMAILS 1000
#define MAX_NAME_LEN 50
#define MAX_EMAIL_LEN 100

typedef struct {
    char name[MAX_NAME_LEN];
    char email[MAX_EMAIL_LEN];
} Subscriber;

Subscriber subscribers[MAX_EMAILS];
int num_subscribers = 0;

void add_subscriber(char *name, char *email) {
    if (num_subscribers >= MAX_EMAILS) {
        printf("Error: Mailing list is full.\n");
        return;
    }

    strncpy(subscribers[num_subscribers].name, name, MAX_NAME_LEN);
    strncpy(subscribers[num_subscribers].email, email, MAX_EMAIL_LEN);

    num_subscribers++;
}

void remove_subscriber(char *email) {
    int i;
    for (i = 0; i < num_subscribers; i++) {
        if (strcmp(subscribers[i].email, email) == 0) {
            subscribers[i] = subscribers[num_subscribers - 1];
            num_subscribers--;
            break;
        }
    }
}

void send_email(char *subject, char *body) {
    int i;
    for (i = 0; i < num_subscribers; i++) {
        printf("Sending email to %s (%s)\n", subscribers[i].name, subscribers[i].email);
    }
}

int main() {
    add_subscriber("Sherlock Holmes", "sherlock@example.com");
    add_subscriber("Dr. John Watson", "john@example.com");
    send_email("A Case of Identity", "My dear Watson, I have just solved a most intriguing case.");

    remove_subscriber("john@example.com");
    send_email("The Adventure of the Speckled Band", "I must warn you, Watson, this is a dangerous case.");

    return 0;
}