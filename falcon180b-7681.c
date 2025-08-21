//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LEN 100
#define MAX_EMAIL_LEN 100
#define MAX_SUBJECTS 100
#define MAX_BODY 1000

typedef struct {
    char name[MAX_NAME_LEN];
    char email[MAX_EMAIL_LEN];
} contact;

typedef struct {
    char subject[MAX_SUBJECTS];
    char body[MAX_BODY];
    int num_recipients;
    contact *recipients;
} message;

void add_contact(contact *contacts, int num_contacts, char *name, char *email) {
    int i;
    for (i = 0; i < num_contacts; i++) {
        if (strcmp(contacts[i].email, email) == 0) {
            strcpy(contacts[i].name, name);
            return;
        }
    }
    strcpy(contacts[num_contacts].name, name);
    strcpy(contacts[num_contacts].email, email);
    num_contacts++;
}

void send_message(contact *contacts, int num_contacts, char *subject, char *body) {
    int i;
    printf("Sending message...\n");
    for (i = 0; i < num_contacts; i++) {
        printf("Sending to %s (%s)...\n", contacts[i].name, contacts[i].email);
    }
}

int main() {
    contact contacts[100];
    int num_contacts = 0;

    add_contact(contacts, num_contacts, "John Doe", "john.doe@example.com");
    add_contact(contacts, num_contacts, "Jane Doe", "jane.doe@example.com");

    message message;
    strcpy(message.subject, "Test Message");
    strcpy(message.body, "This is a test message. Please ignore.");
    message.num_recipients = 2;
    message.recipients = contacts;

    send_message(message.recipients, message.num_recipients, message.subject, message.body);

    return 0;
}