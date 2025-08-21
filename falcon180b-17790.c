//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SUBJECTS 100
#define MAX_MESSAGES 1000
#define MAX_SUBJECT_LENGTH 80
#define MAX_MESSAGE_LENGTH 1024

typedef struct {
    char subject[MAX_SUBJECT_LENGTH];
    char message[MAX_MESSAGE_LENGTH];
    int length;
} message_t;

typedef struct {
    char name[MAX_SUBJECT_LENGTH];
    char email[MAX_SUBJECT_LENGTH];
} subscriber_t;

int num_subscribers = 0;
subscriber_t subscribers[MAX_SUBJECTS];

int num_messages = 0;
message_t messages[MAX_MESSAGES];

void add_subscriber(char* name, char* email) {
    strcpy(subscribers[num_subscribers].name, name);
    strcpy(subscribers[num_subscribers].email, email);
    num_subscribers++;
}

void send_message(char* subject, char* message) {
    message_t msg;
    strcpy(msg.subject, subject);
    strcpy(msg.message, message);
    msg.length = strlen(msg.message);
    messages[num_messages] = msg;
    num_messages++;

    printf("Message sent to %d subscribers.\n", num_subscribers);

    for (int i = 0; i < num_subscribers; i++) {
        send_email(subscribers[i].email, subject, message);
    }
}

void send_email(char* email, char* subject, char* message) {
    printf("Sending email to %s: %s\n", email, message);
}

void list_subscribers() {
    printf("Subscribers:\n");
    for (int i = 0; i < num_subscribers; i++) {
        printf("%s (%s)\n", subscribers[i].name, subscribers[i].email);
    }
}

void list_messages() {
    printf("Messages:\n");
    for (int i = 0; i < num_messages; i++) {
        printf("%s (%d characters)\n", messages[i].subject, messages[i].length);
    }
}

int main() {
    add_subscriber("John Doe", "john@example.com");
    add_subscriber("Jane Doe", "jane@example.com");

    send_message("Hello, world!", "This is a test message.");
    send_message("Important update", "Please read this message carefully.");

    list_subscribers();
    list_messages();

    return 0;
}