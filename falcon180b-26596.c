//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 100
#define MAX_EMAIL_LENGTH 100
#define MAX_SUBJECT_LENGTH 100
#define MAX_BODY_LENGTH 1000

typedef struct {
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAIL_LENGTH];
} contact;

typedef struct {
    char subject[MAX_SUBJECT_LENGTH];
    char body[MAX_BODY_LENGTH];
    contact recipient;
} message;

contact contacts[100];
int num_contacts = 0;

void add_contact(char* name, char* email) {
    strcpy(contacts[num_contacts].name, name);
    strcpy(contacts[num_contacts].email, email);
    num_contacts++;
}

int find_contact_index(char* email) {
    for (int i = 0; i < num_contacts; i++) {
        if (strcmp(contacts[i].email, email) == 0) {
            return i;
        }
    }
    return -1;
}

void send_message(char* subject, char* body, char* recipient_email) {
    int recipient_index = find_contact_index(recipient_email);
    if (recipient_index == -1) {
        printf("Recipient not found.\n");
        return;
    }
    message msg;
    strcpy(msg.subject, subject);
    strcpy(msg.body, body);
    strcpy(msg.recipient.name, contacts[recipient_index].name);
    strcpy(msg.recipient.email, contacts[recipient_index].email);
    printf("Sending message to %s (%s)...\n", msg.recipient.name, msg.recipient.email);
}

void list_contacts() {
    printf("Contacts:\n");
    for (int i = 0; i < num_contacts; i++) {
        printf("%d. %s (%s)\n", i+1, contacts[i].name, contacts[i].email);
    }
}

int main() {
    add_contact("John Doe", "john@example.com");
    add_contact("Jane Doe", "jane@example.com");
    list_contacts();
    send_message("Hello", "How are you?", "john@example.com");
    return 0;
}