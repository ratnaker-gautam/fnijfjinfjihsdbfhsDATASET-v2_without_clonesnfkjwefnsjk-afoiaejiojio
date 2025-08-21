//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NAME_LEN 100
#define MAX_SUBJECT_LEN 100
#define MAX_MESSAGE_LEN 1000

typedef struct {
    char name[MAX_NAME_LEN];
    char email[MAX_NAME_LEN];
} contact;

typedef struct {
    char subject[MAX_SUBJECT_LEN];
    char message[MAX_MESSAGE_LEN];
} email;

void add_contact(contact *contacts, int num_contacts, char *name, char *email) {
    int i;
    for (i = 0; i < num_contacts; i++) {
        if (strcmp(contacts[i].email, email) == 0) {
            printf("Contact already exists.\n");
            return;
        }
    }
    strcpy(contacts[num_contacts].name, name);
    strcpy(contacts[num_contacts].email, email);
    num_contacts++;
}

void send_email(contact *contacts, int num_contacts, char *subject, char *message) {
    int i;
    for (i = 0; i < num_contacts; i++) {
        email email;
        strcpy(email.subject, subject);
        strcpy(email.message, message);
        printf("Sending email to %s (%s)\n", contacts[i].name, contacts[i].email);
    }
}

int main() {
    contact contacts[100];
    int num_contacts = 0;

    while (1) {
        printf("1. Add contact\n");
        printf("2. Send email\n");
        printf("3. Exit\n");
        int choice;
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            char name[MAX_NAME_LEN];
            char email[MAX_NAME_LEN];
            printf("Enter name: ");
            scanf("%s", name);
            printf("Enter email: ");
            scanf("%s", email);
            add_contact(contacts, num_contacts, name, email);
            break;
        case 2:
            char subject[MAX_SUBJECT_LEN];
            char message[MAX_MESSAGE_LEN];
            printf("Enter subject: ");
            scanf("%s", subject);
            printf("Enter message: ");
            scanf("%[^\n]", message);
            send_email(contacts, num_contacts, subject, message);
            break;
        case 3:
            exit(0);
        default:
            printf("Invalid choice.\n");
        }
    }

    return 0;
}