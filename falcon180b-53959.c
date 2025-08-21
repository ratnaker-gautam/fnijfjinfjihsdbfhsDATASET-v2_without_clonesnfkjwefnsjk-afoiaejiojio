//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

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

void print_contacts(contact contacts[], int num_contacts) {
    for (int i = 0; i < num_contacts; i++) {
        printf("%s (%s)\n", contacts[i].name, contacts[i].email);
    }
}

int compare_contacts(const void *a, const void *b) {
    const contact *contact_a = a;
    const contact *contact_b = b;

    return strcmp(contact_a->email, contact_b->email);
}

void send_email(email *email, const contact *contact) {
    printf("Sending email to %s:\n", contact->name);
    printf("Subject: %s\n", email->subject);
    printf("Message:\n%s\n", email->message);
}

int main() {
    contact contacts[] = {{"John Doe", "john.doe@example.com"},
                         {"Jane Doe", "jane.doe@example.com"}};

    int num_contacts = sizeof(contacts) / sizeof(contact);

    qsort(contacts, num_contacts, sizeof(contact), compare_contacts);

    printf("Sorted contacts:\n");
    print_contacts(contacts, num_contacts);

    email email = {"Hello!", "This is a test email."};

    for (int i = 0; i < num_contacts; i++) {
        send_email(&email, &contacts[i]);
    }

    return 0;
}