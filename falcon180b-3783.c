//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LEN 100
#define MAX_EMAIL_LEN 100
#define MAX_SUBJECT_LEN 200
#define MAX_BODY_LEN 500

typedef struct {
    char name[MAX_NAME_LEN];
    char email[MAX_EMAIL_LEN];
} Contact;

typedef struct {
    char subject[MAX_SUBJECT_LEN];
    char body[MAX_BODY_LEN];
} Message;

typedef struct {
    Contact *contacts;
    int num_contacts;
    Message *messages;
    int num_messages;
} MailingList;

void init_mailing_list(MailingList *list) {
    list->contacts = NULL;
    list->num_contacts = 0;
    list->messages = NULL;
    list->num_messages = 0;
}

int add_contact(MailingList *list, char *name, char *email) {
    Contact *contact = malloc(sizeof(Contact));
    if (contact == NULL) {
        return -1;
    }
    strncpy(contact->name, name, MAX_NAME_LEN);
    strncpy(contact->email, email, MAX_EMAIL_LEN);
    list->contacts = realloc(list->contacts, sizeof(Contact) * ++list->num_contacts);
    list->contacts[list->num_contacts - 1] = *contact;
    free(contact);
    return 0;
}

int send_message(MailingList *list, char *subject, char *body) {
    Message *message = malloc(sizeof(Message));
    if (message == NULL) {
        return -1;
    }
    strncpy(message->subject, subject, MAX_SUBJECT_LEN);
    strncpy(message->body, body, MAX_BODY_LEN);
    list->messages = realloc(list->messages, sizeof(Message) * ++list->num_messages);
    list->messages[list->num_messages - 1] = *message;
    free(message);
    return 0;
}

int main() {
    MailingList list;
    init_mailing_list(&list);

    add_contact(&list, "John Doe", "john@example.com");
    add_contact(&list, "Jane Doe", "jane@example.com");

    send_message(&list, "Hello World", "This is a test message.");

    for (int i = 0; i < list.num_contacts; i++) {
        Contact contact = list.contacts[i];
        printf("Name: %s\nEmail: %s\n", contact.name, contact.email);
    }

    for (int i = 0; i < list.num_messages; i++) {
        Message message = list.messages[i];
        printf("Subject: %s\nBody:\n%s\n", message.subject, message.body);
    }

    return 0;
}