//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LEN 100
#define MAX_EMAIL_LEN 100
#define MAX_SUBJECT_LEN 100
#define MAX_MESSAGE_LEN 1000

typedef struct {
    char name[MAX_NAME_LEN];
    char email[MAX_EMAIL_LEN];
} contact;

typedef struct {
    char subject[MAX_SUBJECT_LEN];
    char message[MAX_MESSAGE_LEN];
} email;

void add_contact(contact* contacts, int num_contacts, char* name, char* email) {
    int i;
    for (i = 0; i < num_contacts; i++) {
        if (strcmp(contacts[i].email, email) == 0) {
            strcpy(contacts[i].name, name);
            return;
        }
    }
    strcpy(contacts[num_contacts].name, name);
    strcpy(contacts[num_contacts].email, email);
    num_contacts++;
}

void send_email(contact* contacts, int num_contacts, char* subject, char* message) {
    int i;
    for (i = 0; i < num_contacts; i++) {
        printf("Sending email to %s (%s)\n", contacts[i].name, contacts[i].email);
    }
}

int main() {
    int num_contacts = 0;
    contact* contacts = (contact*) malloc(sizeof(contact));

    while (1) {
        printf("1. Add contact\n2. Send email\n3. Exit\n");
        int choice;
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            char name[MAX_NAME_LEN];
            char email[MAX_EMAIL_LEN];
            printf("Enter name: ");
            scanf("%s", name);
            printf("Enter email: ");
            scanf("%s", email);
            add_contact(contacts, num_contacts, name, email);
            num_contacts++;
            break;
        case 2:
            char subject[MAX_SUBJECT_LEN];
            char message[MAX_MESSAGE_LEN];
            printf("Enter subject: ");
            scanf("%s", subject);
            printf("Enter message: ");
            scanf("%s", message);
            send_email(contacts, num_contacts, subject, message);
            break;
        case 3:
            exit(0);
        default:
            printf("Invalid choice\n");
        }
    }

    return 0;
}