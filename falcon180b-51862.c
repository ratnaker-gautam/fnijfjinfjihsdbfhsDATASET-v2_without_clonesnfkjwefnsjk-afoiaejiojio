//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SUBSCRIBERS 100
#define MAX_EMAILS 100
#define SUBJECT_LENGTH 100
#define BODY_LENGTH 1000

typedef struct {
    char name[50];
    char email[MAX_EMAILS][100];
    int num_emails;
} Subscriber;

Subscriber subscribers[MAX_SUBSCRIBERS];
int num_subscribers = 0;

void add_subscriber(char* name, char* email) {
    strcpy(subscribers[num_subscribers].name, name);
    strcpy(subscribers[num_subscribers].email[0], email);
    subscribers[num_subscribers].num_emails = 1;
    num_subscribers++;
}

void remove_subscriber(int index) {
    num_subscribers--;
    for (int i = index; i < num_subscribers; i++) {
        strcpy(subscribers[i].name, subscribers[i+1].name);
        strcpy(subscribers[i].email[0], subscribers[i+1].email[0]);
        subscribers[i].num_emails = subscribers[i+1].num_emails;
    }
}

void send_email(char* subject, char* body, int recipient_index) {
    printf("Sending email to %s...\n", subscribers[recipient_index].email[0]);
}

int main() {
    add_subscriber("John Doe", "john.doe@example.com");
    add_subscriber("Jane Doe", "jane.doe@example.com");

    send_email("Test Email", "Hello World!", 0);

    remove_subscriber(0);

    send_email("Test Email", "Hello World!", 0);

    return 0;
}