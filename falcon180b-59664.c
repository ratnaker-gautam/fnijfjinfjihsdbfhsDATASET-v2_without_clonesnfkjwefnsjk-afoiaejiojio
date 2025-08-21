//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SUBSCRIBERS 1000
#define MAX_EMAIL_LENGTH 100
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAIL_LENGTH];
} Subscriber;

Subscriber subscribers[MAX_SUBSCRIBERS];
int num_subscribers = 0;

void add_subscriber(char* name, char* email) {
    if (num_subscribers >= MAX_SUBSCRIBERS) {
        printf("Error: cannot add more subscribers.\n");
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
            num_subscribers--;

            for (int j = i; j < num_subscribers; j++) {
                strcpy(subscribers[j].name, subscribers[j+1].name);
                strcpy(subscribers[j].email, subscribers[j+1].email);
            }

            break;
        }
    }
}

void send_email(char* name, char* email) {
    printf("Sending email to %s (%s)...\n", name, email);
}

void send_emails() {
    int i;

    for (i = 0; i < num_subscribers; i++) {
        send_email(subscribers[i].name, subscribers[i].email);
    }
}

int main() {
    add_subscriber("John Doe", "john@example.com");
    add_subscriber("Jane Smith", "jane@example.com");

    send_emails();

    remove_subscriber("john@example.com");

    send_emails();

    return 0;
}