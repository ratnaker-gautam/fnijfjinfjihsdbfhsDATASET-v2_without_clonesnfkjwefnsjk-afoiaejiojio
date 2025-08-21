//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NAME_LEN 50
#define MAX_EMAIL_LEN 100
#define MAX_SUBJECTS_LEN 100
#define MAX_BODY_LEN 1000

typedef struct {
    char name[MAX_NAME_LEN];
    char email[MAX_EMAIL_LEN];
} Contact;

typedef struct {
    char subject[MAX_SUBJECTS_LEN];
    char body[MAX_BODY_LEN];
} Message;

void add_contact(Contact* contacts, int num_contacts, char* name, char* email) {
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

void send_message(Contact* contacts, int num_contacts, Message message) {
    int i;
    for (i = 0; i < num_contacts; i++) {
        printf("Sending message to %s (%s)\n", contacts[i].name, contacts[i].email);
        printf("Subject: %s\n", message.subject);
        printf("Body:\n%s\n", message.body);
    }
}

int main() {
    Contact contacts[100];
    int num_contacts = 0;

    add_contact(contacts, num_contacts, "John Doe", "john.doe@example.com");
    add_contact(contacts, num_contacts, "Jane Smith", "jane.smith@example.com");

    Message message;
    strcpy(message.subject, "Test Message");
    strcpy(message.body, "Hello, this is a test message. ");

    send_message(contacts, num_contacts, message);

    return 0;
}