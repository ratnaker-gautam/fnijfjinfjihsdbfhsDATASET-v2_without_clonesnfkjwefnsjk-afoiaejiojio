//GEMINI-pro DATASET v1.0 Category: Mailing list manager ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LEN 256
#define MAX_EMAIL_LEN 256
#define MAX_SUBJECT_LEN 256
#define MAX_BODY_LEN 1024
#define MAX_LIST_SIZE 100

typedef struct {
    char name[MAX_NAME_LEN];
    char email[MAX_EMAIL_LEN];
} subscriber;

typedef struct {
    char subject[MAX_SUBJECT_LEN];
    char body[MAX_BODY_LEN];
} message;

typedef struct {
    subscriber subscribers[MAX_LIST_SIZE];
    int num_subscribers;
    message messages[MAX_LIST_SIZE];
    int num_messages;
} mailing_list;

void add_subscriber(mailing_list *list, const char *name, const char *email) {
    if (list->num_subscribers < MAX_LIST_SIZE) {
        strcpy(list->subscribers[list->num_subscribers].name, name);
        strcpy(list->subscribers[list->num_subscribers].email, email);
        list->num_subscribers++;
    } else {
        printf("Error: mailing list is full.\n");
    }
}

void send_message(mailing_list *list, const char *subject, const char *body) {
    if (list->num_messages < MAX_LIST_SIZE) {
        strcpy(list->messages[list->num_messages].subject, subject);
        strcpy(list->messages[list->num_messages].body, body);
        list->num_messages++;
    } else {
        printf("Error: mailing list is full.\n");
    }
}

void print_list(mailing_list *list) {
    for (int i = 0; i < list->num_subscribers; i++) {
        printf("%s (%s)\n", list->subscribers[i].name, list->subscribers[i].email);
    }
}

void print_messages(mailing_list *list) {
    for (int i = 0; i < list->num_messages; i++) {
        printf("%s\n", list->messages[i].subject);
        printf("%s\n", list->messages[i].body);
        printf("\n");
    }
}

int main() {
    mailing_list list;
    list.num_subscribers = 0;
    list.num_messages = 0;

    // Add some subscribers
    add_subscriber(&list, "John Doe", "john.doe@example.com");
    add_subscriber(&list, "Jane Doe", "jane.doe@example.com");
    add_subscriber(&list, "Jack Doe", "jack.doe@example.com");

    // Send a message
    send_message(&list, "Welcome to the mailing list", "This is a test message.");

    // Print the list of subscribers
    print_list(&list);

    // Print the messages
    print_messages(&list);

    return 0;
}