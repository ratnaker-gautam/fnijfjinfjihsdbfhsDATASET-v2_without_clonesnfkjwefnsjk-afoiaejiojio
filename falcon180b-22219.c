//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NAME_LENGTH 50
#define MAX_EMAIL_LENGTH 100
#define MAX_SUBJECTS 100
#define MAX_BODY_LENGTH 1000

typedef struct {
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAIL_LENGTH];
} contact;

typedef struct {
    char subject[MAX_SUBJECTS];
    char body[MAX_BODY_LENGTH];
} message;

contact contacts[100];
int num_contacts = 0;

void add_contact(char* name, char* email) {
    strcpy(contacts[num_contacts].name, name);
    strcpy(contacts[num_contacts].email, email);
    num_contacts++;
}

void remove_contact(int index) {
    if (index >= 0 && index < num_contacts) {
        for (int i = index; i < num_contacts - 1; i++) {
            strcpy(contacts[i].name, contacts[i + 1].name);
            strcpy(contacts[i].email, contacts[i + 1].email);
        }
        num_contacts--;
    }
}

void send_message(char* subject, char* body) {
    for (int i = 0; i < num_contacts; i++) {
        message msg;
        strcpy(msg.subject, subject);
        strcpy(msg.body, body);
        printf("Sending message to %s (%s)\n", contacts[i].name, contacts[i].email);
    }
}

int main() {
    add_contact("John Doe", "john.doe@example.com");
    add_contact("Jane Doe", "jane.doe@example.com");

    send_message("Hello World!", "This is a test message.");

    remove_contact(0);

    send_message("Goodbye Cruel World!", "This is the last message.");

    return 0;
}