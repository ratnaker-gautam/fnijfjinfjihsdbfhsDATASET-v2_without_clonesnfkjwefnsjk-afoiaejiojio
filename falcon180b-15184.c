//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LEN 100
#define MAX_EMAIL_LEN 100
#define MAX_SUBJECT_LEN 100
#define MAX_BODY_LEN 1000

typedef struct {
    char name[MAX_NAME_LEN];
    char email[MAX_EMAIL_LEN];
} contact;

typedef struct {
    char subject[MAX_SUBJECT_LEN];
    char body[MAX_BODY_LEN];
} message;

contact contacts[100];
int num_contacts = 0;

void add_contact(contact c) {
    contacts[num_contacts++] = c;
}

void remove_contact(int index) {
    memmove(&contacts[index], &contacts[index + 1], (num_contacts - index - 1) * sizeof(contact));
    num_contacts--;
}

void print_contacts() {
    printf("Name\tEmail\n");
    for (int i = 0; i < num_contacts; i++) {
        printf("%s\t%s\n", contacts[i].name, contacts[i].email);
    }
}

void send_message(message m, contact c) {
    printf("Sending message to %s:\n", c.email);
    printf("Subject: %s\n", m.subject);
    printf("Body:\n%s\n", m.body);
}

int main() {
    add_contact((contact) {"John", "john@example.com"});
    add_contact((contact) {"Jane", "jane@example.com"});

    print_contacts();

    message m = {"Hello World", "This is a test message."};
    send_message(m, (contact) {"John", "john@example.com"});

    remove_contact(0);

    print_contacts();

    return 0;
}