//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LEN 50
#define MAX_EMAIL_LEN 80
#define MAX_SUBJECTS 100
#define MAX_BODY 1000

typedef struct {
    char name[MAX_NAME_LEN];
    char email[MAX_EMAIL_LEN];
} contact;

typedef struct {
    char subject[MAX_SUBJECTS];
    char body[MAX_BODY];
} message;

contact contacts[100];
int num_contacts = 0;

message messages[100];
int num_messages = 0;

void add_contact(char* name, char* email) {
    strcpy(contacts[num_contacts].name, name);
    strcpy(contacts[num_contacts].email, email);
    num_contacts++;
}

void remove_contact(int index) {
    for (int i = index; i < num_contacts - 1; i++) {
        strcpy(contacts[i].name, contacts[i + 1].name);
        strcpy(contacts[i].email, contacts[i + 1].email);
    }
    num_contacts--;
}

void add_message(char* subject, char* body) {
    strcpy(messages[num_messages].subject, subject);
    strcpy(messages[num_messages].body, body);
    num_messages++;
}

void remove_message(int index) {
    for (int i = index; i < num_messages - 1; i++) {
        strcpy(messages[i].subject, messages[i + 1].subject);
        strcpy(messages[i].body, messages[i + 1].body);
    }
    num_messages--;
}

void send_message(int contact_index, int message_index) {
    char to[MAX_EMAIL_LEN];
    strcpy(to, contacts[contact_index].email);
    char subject[MAX_SUBJECTS];
    strcpy(subject, messages[message_index].subject);
    char body[MAX_BODY];
    strcpy(body, messages[message_index].body);
    printf("Sending message to %s with subject %s\n", to, subject);
    printf("Message body:\n%s\n", body);
}

int main() {
    add_contact("John Doe", "johndoe@example.com");
    add_contact("Jane Doe", "janedoe@example.com");
    add_message("Test Message", "This is a test message!");
    send_message(0, 0);
    remove_contact(0);
    send_message(0, 0);
    return 0;
}