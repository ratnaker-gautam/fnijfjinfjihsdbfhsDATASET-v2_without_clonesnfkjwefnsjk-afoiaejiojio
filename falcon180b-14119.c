//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 50
#define MAX_EMAIL_LENGTH 100
#define MAX_SUBJECTS 100
#define MAX_BODY 1000

typedef struct {
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAIL_LENGTH];
} contact;

typedef struct {
    char subject[MAX_SUBJECTS];
    char body[MAX_BODY];
} message;

void add_contact(contact* contacts, int num_contacts, char* name, char* email) {
    for (int i = 0; i < num_contacts; i++) {
        if (strcmp(contacts[i].email, email) == 0) {
            printf("Contact already exists.\n");
            return;
        }
    }

    strcpy(contacts[num_contacts].name, name);
    strcpy(contacts[num_contacts].email, email);
    num_contacts++;
}

void remove_contact(contact* contacts, int num_contacts, char* email) {
    for (int i = 0; i < num_contacts; i++) {
        if (strcmp(contacts[i].email, email) == 0) {
            for (int j = i; j < num_contacts - 1; j++) {
                strcpy(contacts[j].name, contacts[j + 1].name);
                strcpy(contacts[j].email, contacts[j + 1].email);
            }
            num_contacts--;
            return;
        }
    }

    printf("Contact not found.\n");
}

void send_message(contact* contacts, int num_contacts, message* message) {
    printf("Sending message to %d contacts...\n", num_contacts);
    for (int i = 0; i < num_contacts; i++) {
        printf("Sending message to %s <%s>\n", contacts[i].name, contacts[i].email);
    }
}

int main() {
    contact contacts[100];
    int num_contacts = 0;

    add_contact(contacts, num_contacts, "John Doe", "john.doe@example.com");
    add_contact(contacts, num_contacts, "Jane Doe", "jane.doe@example.com");

    message message = {"Hello World!", "This is a test message."};
    send_message(contacts, num_contacts, &message);

    remove_contact(contacts, num_contacts, "john.doe@example.com");

    send_message(contacts, num_contacts, &message);

    return 0;
}