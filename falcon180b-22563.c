//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SUBSCRIBERS 1000
#define MAX_EMAIL_LENGTH 100
#define SUBJECT_LENGTH 50
#define BODY_LENGTH 500

typedef struct {
    char name[MAX_EMAIL_LENGTH];
    char email[MAX_EMAIL_LENGTH];
} Subscriber;

typedef struct {
    char subject[SUBJECT_LENGTH];
    char body[BODY_LENGTH];
} Message;

Subscriber subscribers[MAX_SUBSCRIBERS];
int num_subscribers;

void add_subscriber(char* name, char* email) {
    strncpy(subscribers[num_subscribers].name, name, MAX_EMAIL_LENGTH);
    strncpy(subscribers[num_subscribers].email, email, MAX_EMAIL_LENGTH);
    num_subscribers++;
}

int find_subscriber(char* email) {
    for (int i = 0; i < num_subscribers; i++) {
        if (strcmp(subscribers[i].email, email) == 0) {
            return i;
        }
    }
    return -1;
}

void send_message(char* subject, char* body) {
    for (int i = 0; i < num_subscribers; i++) {
        char* subscriber_email = subscribers[i].email;
        char* subscriber_name = subscribers[i].name;
        char* to = malloc(strlen(subscriber_name) + strlen(subscriber_email) + 2);
        sprintf(to, "%s <%s>", subscriber_name, subscriber_email);
        char* message = malloc(strlen(body) + strlen(subscriber_name) + 100);
        sprintf(message, "To: %s\r\nSubject: %s\r\n\r\n%s", to, subject, body);
        system("echo -e \"$message\" | ssmtp $to");
        free(to);
        free(message);
    }
}

int main() {
    add_subscriber("John Doe", "john@example.com");
    add_subscriber("Jane Doe", "jane@example.com");
    send_message("Test Message", "Hello, World!");
    return 0;
}