//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: Dennis Ritchie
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

void add_message(char* subject, char* body) {
    strcpy(messages[num_messages].subject, subject);
    strcpy(messages[num_messages].body, body);
    num_messages++;
}

void send_messages() {
    for (int i = 0; i < num_contacts; i++) {
        printf("Sending message to %s...\n", contacts[i].email);
        for (int j = 0; j < num_messages; j++) {
            char message_body[MAX_BODY];
            sprintf(message_body, "Subject: %s\r\n\r\n%s", messages[j].subject, messages[j].body);
            system("echo -e \"$message_body\" | mail -s \"$messages[j].subject\" \"$contacts[i].email\"");
        }
    }
}

int main() {
    add_contact("John Doe", "johndoe@example.com");
    add_contact("Jane Doe", "janedoe@example.com");
    add_message("Hello World", "This is a test message.");
    add_message("Test Message", "This is another test message.");
    send_messages();
    return 0;
}