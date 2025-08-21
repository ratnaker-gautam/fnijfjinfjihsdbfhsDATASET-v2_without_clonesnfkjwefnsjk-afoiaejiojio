//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LEN 100
#define MAX_EMAIL_LEN 100
#define MAX_SUBJECT_LEN 200
#define MAX_BODY_LEN 1000

typedef struct {
    char name[MAX_NAME_LEN];
    char email[MAX_EMAIL_LEN];
} contact;

typedef struct {
    contact recipient;
    char subject[MAX_SUBJECT_LEN];
    char body[MAX_BODY_LEN];
} message;

contact contacts[100];
int num_contacts = 0;

void add_contact(char *name, char *email) {
    strcpy(contacts[num_contacts].name, name);
    strcpy(contacts[num_contacts].email, email);
    num_contacts++;
}

void send_message(message *msg) {
    printf("Sending message to %s (%s)\n", msg->recipient.name, msg->recipient.email);
    printf("Subject: %s\n", msg->subject);
    printf("Body:\n%s\n", msg->body);
}

void main() {
    add_contact("John Doe", "john.doe@example.com");
    add_contact("Jane Doe", "jane.doe@example.com");

    message msg1;
    strcpy(msg1.recipient.name, "John Doe");
    strcpy(msg1.recipient.email, "john.doe@example.com");
    strcpy(msg1.subject, "Test Message");
    strcpy(msg1.body, "Hello, John!");
    send_message(&msg1);

    message msg2;
    strcpy(msg2.recipient.name, "Jane Doe");
    strcpy(msg2.recipient.email, "jane.doe@example.com");
    strcpy(msg2.subject, "Another Test Message");
    strcpy(msg2.body, "Hi, Jane!");
    send_message(&msg2);
}