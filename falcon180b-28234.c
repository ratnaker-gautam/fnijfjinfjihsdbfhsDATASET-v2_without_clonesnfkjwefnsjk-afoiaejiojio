//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 100
#define MAX_EMAIL_LENGTH 100
#define MAX_SUBJECT_LENGTH 100
#define MAX_MESSAGE_LENGTH 1000

typedef struct {
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAIL_LENGTH];
} contact;

typedef struct {
    char subject[MAX_SUBJECT_LENGTH];
    char message[MAX_MESSAGE_LENGTH];
} email;

contact contacts[100];
int num_contacts = 0;

void add_contact(char *name, char *email) {
    strcpy(contacts[num_contacts].name, name);
    strcpy(contacts[num_contacts].email, email);
    num_contacts++;
}

int find_contact(char *email) {
    for (int i = 0; i < num_contacts; i++) {
        if (strcmp(contacts[i].email, email) == 0) {
            return i;
        }
    }
    return -1;
}

void send_email(char *subject, char *message, int contact_index) {
    email mail;
    strcpy(mail.subject, subject);
    strcpy(mail.message, message);
    printf("Sending email to %s (%s)\n", contacts[contact_index].name, contacts[contact_index].email);
    printf("Subject: %s\n", mail.subject);
    printf("Message:\n%s\n", mail.message);
}

int main() {
    add_contact("John Doe", "john@example.com");
    add_contact("Jane Smith", "jane@example.com");

    send_email("Test Email", "Hello World!", find_contact("john@example.com"));
    send_email("Another Test Email", "How are you doing?", find_contact("jane@example.com"));

    return 0;
}