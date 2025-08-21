//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NAME_LEN 50
#define MAX_EMAIL_LEN 100
#define MAX_SUBJECTS 100
#define MAX_BODY 1000

typedef struct {
    char name[MAX_NAME_LEN];
    char email[MAX_EMAIL_LEN];
} Contact;

typedef struct {
    char subject[MAX_SUBJECTS];
    char body[MAX_BODY];
} Message;

void add_contact(Contact *contacts, int *num_contacts, char *name, char *email) {
    strcpy(contacts[*num_contacts].name, name);
    strcpy(contacts[*num_contacts].email, email);
    (*num_contacts)++;
}

void print_contacts(Contact *contacts, int num_contacts) {
    for (int i = 0; i < num_contacts; i++) {
        printf("Name: %s\nEmail: %s\n", contacts[i].name, contacts[i].email);
    }
}

void send_message(Message *message, Contact *contacts, int num_contacts) {
    printf("Subject: %s\n", message->subject);
    printf("Body:\n%s\n", message->body);

    for (int i = 0; i < num_contacts; i++) {
        printf("Sending message to %s (%s)\n", contacts[i].name, contacts[i].email);
    }
}

int main() {
    Contact contacts[10];
    int num_contacts = 0;

    add_contact(contacts, &num_contacts, "John Doe", "john.doe@example.com");
    add_contact(contacts, &num_contacts, "Jane Doe", "jane.doe@example.com");

    Message message;
    strcpy(message.subject, "Test Message");
    strcpy(message.body, "Hello, this is a test message!");

    send_message(&message, contacts, num_contacts);

    return 0;
}