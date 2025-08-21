//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 100
#define MAX_EMAIL_LENGTH 100
#define MAX_SUBJECT_LENGTH 200
#define MAX_MESSAGE_LENGTH 2000

typedef struct {
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAIL_LENGTH];
} contact;

typedef struct {
    contact *contacts;
    int num_contacts;
    int max_contacts;
} mailing_list;

void init_mailing_list(mailing_list *list) {
    list->contacts = NULL;
    list->num_contacts = 0;
    list->max_contacts = 0;
}

int add_contact(mailing_list *list, char *name, char *email) {
    contact *new_contact = malloc(sizeof(contact));
    if (new_contact == NULL) {
        printf("Error: Out of memory.\n");
        return -1;
    }

    strncpy(new_contact->name, name, MAX_NAME_LENGTH);
    strncpy(new_contact->email, email, MAX_EMAIL_LENGTH);

    if (list->num_contacts >= list->max_contacts) {
        list->max_contacts += 10;
        list->contacts = realloc(list->contacts, sizeof(contact) * list->max_contacts);
    }

    list->contacts[list->num_contacts] = *new_contact;
    list->num_contacts++;

    return 0;
}

int remove_contact(mailing_list *list, char *email) {
    int i;
    for (i = 0; i < list->num_contacts; i++) {
        if (strcmp(list->contacts[i].email, email) == 0) {
            free(list->contacts[i].name);
            free(list->contacts[i].email);

            list->num_contacts--;
            memmove(&list->contacts[i], &list->contacts[i+1], sizeof(contact) * (list->num_contacts - i));

            if (list->num_contacts < list->max_contacts / 2) {
                list->max_contacts -= 10;
                list->contacts = realloc(list->contacts, sizeof(contact) * list->max_contacts);
            }

            return 0;
        }
    }

    printf("Contact not found.\n");
    return -1;
}

int send_email(mailing_list *list, char *subject, char *message) {
    int i;
    for (i = 0; i < list->num_contacts; i++) {
        printf("Sending email to %s (%s)\n", list->contacts[i].name, list->contacts[i].email);
    }

    return 0;
}

int main() {
    mailing_list list;
    init_mailing_list(&list);

    add_contact(&list, "John Doe", "john@example.com");
    add_contact(&list, "Jane Doe", "jane@example.com");

    send_email(&list, "Test Email", "This is a test email sent from the mailing list manager.");

    remove_contact(&list, "john@example.com");

    send_email(&list, "Test Email 2", "This is another test email sent from the mailing list manager.");

    return 0;
}