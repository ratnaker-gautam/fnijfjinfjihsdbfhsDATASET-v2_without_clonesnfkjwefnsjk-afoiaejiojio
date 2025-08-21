//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LEN 100
#define MAX_EMAIL_LEN 100
#define MAX_SUBJECT_LEN 100
#define MAX_MESSAGE_LEN 1000

typedef struct {
    char name[MAX_NAME_LEN];
    char email[MAX_EMAIL_LEN];
} contact;

contact contacts[100];
int num_contacts = 0;

void add_contact() {
    num_contacts++;
}

void remove_contact() {
    num_contacts--;
}

void print_contacts() {
    for (int i = 0; i < num_contacts; i++) {
        printf("%s <%s>\n", contacts[i].name, contacts[i].email);
    }
}

void send_email(contact recipient, char* subject, char* message) {
    printf("Sending email to %s (%s) with subject '%s' and message:\n%s", recipient.name, recipient.email, subject, message);
}

int main() {
    add_contact();
    add_contact();

    contacts[0].name[0] = 'J';
    strcpy(contacts[0].email, "johndoe@example.com");

    contacts[1].name[0] = 'J';
    strcpy(contacts[1].email, "janedoe@example.com");

    print_contacts();

    send_email(contacts[0], "Hello", "How are you?");
    send_email(contacts[1], "Hi", "What's up?");

    return 0;
}