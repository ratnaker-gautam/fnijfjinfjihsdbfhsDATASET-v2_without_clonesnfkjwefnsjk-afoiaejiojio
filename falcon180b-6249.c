//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LEN 100
#define MAX_EMAIL_LEN 100
#define MAX_LIST_SIZE 1000

typedef struct {
    char name[MAX_NAME_LEN];
    char email[MAX_EMAIL_LEN];
} Contact;

typedef struct {
    Contact contacts[MAX_LIST_SIZE];
    int num_contacts;
} MailingList;

void init_mailing_list(MailingList *ml) {
    ml->num_contacts = 0;
}

int add_contact(MailingList *ml, const char *name, const char *email) {
    if (ml->num_contacts >= MAX_LIST_SIZE) {
        printf("Error: Mailing list is full.\n");
        return -1;
    }

    Contact *c = &ml->contacts[ml->num_contacts];
    strncpy(c->name, name, MAX_NAME_LEN);
    strncpy(c->email, email, MAX_EMAIL_LEN);

    ml->num_contacts++;

    return 0;
}

int remove_contact(MailingList *ml, const char *email) {
    for (int i = 0; i < ml->num_contacts; i++) {
        if (strcmp(ml->contacts[i].email, email) == 0) {
            memmove(&ml->contacts[i], &ml->contacts[i+1], sizeof(Contact) * (ml->num_contacts - i - 1));
            ml->num_contacts--;
            return 0;
        }
    }

    printf("Error: Contact not found.\n");
    return -1;
}

int send_email(const char *name, const char *email, const char *subject, const char *message) {
    printf("Sending email to %s (%s) with subject '%s' and message:\n%s", name, email, subject, message);
    return 0;
}

int main() {
    MailingList ml;
    init_mailing_list(&ml);

    add_contact(&ml, "John Doe", "john@example.com");
    add_contact(&ml, "Jane Doe", "jane@example.com");

    send_email("John Doe", "john@example.com", "Test Email", "Hello, John!");
    send_email("Jane Doe", "jane@example.com", "Test Email", "Hello, Jane!");

    remove_contact(&ml, "john@example.com");

    send_email("John Doe", "john@example.com", "Test Email", "Hello, John! (again)");

    return 0;
}