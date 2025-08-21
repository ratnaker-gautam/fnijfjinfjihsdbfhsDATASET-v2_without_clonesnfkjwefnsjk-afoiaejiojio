//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 50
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

contact* create_contact(char* name, char* email) {
    contact* c = (contact*) malloc(sizeof(contact));
    strcpy(c->name, name);
    strcpy(c->email, email);
    return c;
}

email* create_email(char* subject, char* message) {
    email* e = (email*) malloc(sizeof(email));
    strcpy(e->subject, subject);
    strcpy(e->message, message);
    return e;
}

void send_email(contact* c, email* e) {
    printf("sending email to %s (%s):\nsubject: %s\nmessage:\n%s\n", c->name, c->email, e->subject, e->message);
}

void main() {
    contact* contacts = NULL;
    int num_contacts = 0;

    char input[100];
    while (fgets(input, sizeof(input), stdin)!= NULL) {
        if (strcmp(input, "add_contact") == 0) {
            char name[MAX_NAME_LENGTH];
            char email[MAX_EMAIL_LENGTH];
            printf("enter name: ");
            fgets(name, sizeof(name), stdin);
            printf("enter email: ");
            fgets(email, sizeof(email), stdin);

            contact* c = create_contact(name, email);
            contacts = (contact*) realloc(contacts, sizeof(contact) * (num_contacts + 1));
            contacts[num_contacts] = *c;
            num_contacts++;
        }
        else if (strcmp(input, "send_email") == 0) {
            char subject[MAX_SUBJECT_LENGTH];
            char message[MAX_MESSAGE_LENGTH];
            printf("enter subject: ");
            fgets(subject, sizeof(subject), stdin);
            printf("enter message: ");
            fgets(message, sizeof(message), stdin);

            email* e = create_email(subject, message);

            for (int i = 0; i < num_contacts; i++) {
                send_email(&contacts[i], e);
            }
        }
        else {
            printf("invalid command\n");
        }
    }

    free(contacts);
}