//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NAME_LENGTH 100
#define MAX_EMAIL_LENGTH 100
#define MAX_SUBJECT_LENGTH 200
#define MAX_MESSAGE_LENGTH 1000

typedef struct {
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAIL_LENGTH];
} contact;

typedef struct {
    int num_contacts;
    contact contacts[100];
} mailing_list;

void add_contact(mailing_list* list, char* name, char* email) {
    int i;
    for (i = 0; i < list->num_contacts; i++) {
        if (strcmp(list->contacts[i].email, email) == 0) {
            printf("Contact already exists.\n");
            return;
        }
    }
    strcpy(list->contacts[list->num_contacts].name, name);
    strcpy(list->contacts[list->num_contacts].email, email);
    list->num_contacts++;
}

void remove_contact(mailing_list* list, char* email) {
    int i;
    for (i = 0; i < list->num_contacts; i++) {
        if (strcmp(list->contacts[i].email, email) == 0) {
            memmove(&list->contacts[i], &list->contacts[i+1], sizeof(contact) * (list->num_contacts - i - 1));
            list->num_contacts--;
            return;
        }
    }
    printf("Contact not found.\n");
}

void send_email(mailing_list* list, char* subject, char* message) {
    int i;
    for (i = 0; i < list->num_contacts; i++) {
        printf("Sending email to %s...\n", list->contacts[i].email);
    }
}

int main() {
    mailing_list list;
    list.num_contacts = 0;

    add_contact(&list, "John Doe", "john@example.com");
    add_contact(&list, "Jane Smith", "jane@example.com");

    remove_contact(&list, "john@example.com");

    send_email(&list, "Test Email", "This is a test email.");

    return 0;
}