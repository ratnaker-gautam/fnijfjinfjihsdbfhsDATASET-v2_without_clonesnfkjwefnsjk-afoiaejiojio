//GEMINI-pro DATASET v1.0 Category: Educational ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 256
#define MAX_COLOR_LENGTH 256
#define MAX_MESSAGE_LENGTH 1024
#define MAX_CONTACTS 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    char color[MAX_COLOR_LENGTH];
} contact;

typedef struct {
    char message[MAX_MESSAGE_LENGTH];
    contact sender;
    contact receiver;
} message;

message messages[MAX_CONTACTS];
int num_messages = 0;

void add_contact(contact *c) {
    if (num_messages < MAX_CONTACTS) {
        messages[num_messages].sender = *c;
        num_messages++;
    } else {
        printf("Sorry, your contact list is full.\n");
    }
}

void add_message(message *m) {
    if (num_messages < MAX_CONTACTS) {
        messages[num_messages] = *m;
        num_messages++;
    } else {
        printf("Sorry, your message inbox is full.\n");
    }
}

void print_messages() {
    for (int i = 0; i < num_messages; i++) {
        printf("From: %s (%s)\n", messages[i].sender.name, messages[i].sender.color);
        printf("To: %s (%s)\n", messages[i].receiver.name, messages[i].receiver.color);
        printf("Message: %s\n\n", messages[i].message);
    }
}

int main() {
    contact c1 = {"Alice", "blue"};
    contact c2 = {"Bob", "green"};
    message m1 = {"Hello, Bob!", c1, c2};
    message m2 = {"Hello, Alice!", c2, c1};
    add_contact(&c1);
    add_contact(&c2);
    add_message(&m1);
    add_message(&m2);
    print_messages();
    return 0;
}