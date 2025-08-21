//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LEN 64
#define MAX_EMAIL_LEN 256
#define MAX_MESSAGES 100

typedef struct {
    char name[MAX_NAME_LEN];
    char email[MAX_EMAIL_LEN];
} Contact;

typedef struct {
    Contact contacts[MAX_MESSAGES];
    int num_contacts;
} MailingList;

void init_mailing_list(MailingList *list) {
    list->num_contacts = 0;
}

int add_contact(MailingList *list, const char *name, const char *email) {
    if (list->num_contacts >= MAX_MESSAGES) {
        printf("Error: mailing list is full.\n");
        return -1;
    }

    strcpy(list->contacts[list->num_contacts].name, name);
    strcpy(list->contacts[list->num_contacts].email, email);

    list->num_contacts++;

    return 0;
}

int remove_contact(MailingList *list, const char *email) {
    int i;

    for (i = 0; i < list->num_contacts; i++) {
        if (strcmp(list->contacts[i].email, email) == 0) {
            memmove(&list->contacts[i], &list->contacts[i+1],
                    (list->num_contacts - i - 1) * sizeof(Contact));
            list->num_contacts--;
            return 0;
        }
    }

    printf("Error: contact not found.\n");
    return -1;
}

int send_message(MailingList *list, const char *subject, const char *message) {
    int i;

    printf("Sending message to %d contacts:\n", list->num_contacts);

    for (i = 0; i < list->num_contacts; i++) {
        printf("To: %s <%s>\n", list->contacts[i].name, list->contacts[i].email);
    }

    return 0;
}

int main() {
    MailingList list;

    init_mailing_list(&list);

    add_contact(&list, "John Doe", "john.doe@example.com");
    add_contact(&list, "Jane Doe", "jane.doe@example.com");

    send_message(&list, "Hello, world!", "This is a test message.");

    remove_contact(&list, "john.doe@example.com");

    send_message(&list, "Goodbye, John!", "You have been removed from the mailing list.");

    return 0;
}