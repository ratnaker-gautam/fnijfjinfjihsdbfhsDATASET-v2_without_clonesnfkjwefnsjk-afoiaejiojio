//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LEN 50
#define MAX_EMAIL_LEN 100
#define MAX_LIST_SIZE 100

typedef struct {
    char name[MAX_NAME_LEN];
    char email[MAX_EMAIL_LEN];
} Contact;

typedef struct {
    Contact contacts[MAX_LIST_SIZE];
    int size;
} MailingList;

void init_contact(Contact *c) {
    strcpy(c->name, "");
    strcpy(c->email, "");
}

void init_mailing_list(MailingList *ml) {
    ml->size = 0;
}

int add_contact(MailingList *ml, Contact c) {
    if (ml->size >= MAX_LIST_SIZE) {
        printf("Error: mailing list is full\n");
        return -1;
    }

    ml->contacts[ml->size] = c;
    ml->size++;

    return 0;
}

int remove_contact(MailingList *ml, char *email) {
    int i;

    for (i = 0; i < ml->size; i++) {
        if (strcmp(ml->contacts[i].email, email) == 0) {
            ml->size--;

            for (int j = i; j < ml->size; j++) {
                ml->contacts[j] = ml->contacts[j + 1];
            }

            return 0;
        }
    }

    printf("Error: contact not found\n");
    return -1;
}

int send_mail(MailingList *ml, char *subject, char *body) {
    int i;

    printf("Sending mail to %d contacts...\n", ml->size);

    for (i = 0; i < ml->size; i++) {
        printf("Sending mail to %s (%s)...\n", ml->contacts[i].name, ml->contacts[i].email);
    }

    return 0;
}

int main() {
    MailingList ml;
    init_mailing_list(&ml);

    Contact c;
    init_contact(&c);

    strcpy(c.name, "John Doe");
    strcpy(c.email, "john.doe@example.com");

    add_contact(&ml, c);

    send_mail(&ml, "Test mail", "This is a test mail. ");

    remove_contact(&ml, "john.doe@example.com");

    send_mail(&ml, "Test mail 2", "This is another test mail. ");

    return 0;
}