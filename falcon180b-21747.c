//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NAME_LEN 100
#define MAX_EMAIL_LEN 100
#define MAX_SUBJECT_LEN 200
#define MAX_BODY_LEN 1000

typedef struct {
    char name[MAX_NAME_LEN];
    char email[MAX_EMAIL_LEN];
} Contact;

typedef struct {
    char subject[MAX_SUBJECT_LEN];
    char body[MAX_BODY_LEN];
} Message;

Contact contacts[100];
int num_contacts = 0;

void add_contact(char* name, char* email) {
    strcpy(contacts[num_contacts].name, name);
    strcpy(contacts[num_contacts].email, email);
    num_contacts++;
}

int find_contact(char* email) {
    for (int i = 0; i < num_contacts; i++) {
        if (strcmp(contacts[i].email, email) == 0) {
            return i;
        }
    }
    return -1;
}

void send_message(char* subject, char* body) {
    for (int i = 0; i < num_contacts; i++) {
        Message msg;
        strcpy(msg.subject, subject);
        strcpy(msg.body, body);
        printf("Sending message to %s...\n", contacts[i].name);
        printf("Subject: %s\n", msg.subject);
        printf("Body:\n%s\n", msg.body);
    }
}

int main() {
    add_contact("John Doe", "john.doe@example.com");
    add_contact("Jane Doe", "jane.doe@example.com");

    send_message("Hello, World!", "This is a test message.");

    return 0;
}