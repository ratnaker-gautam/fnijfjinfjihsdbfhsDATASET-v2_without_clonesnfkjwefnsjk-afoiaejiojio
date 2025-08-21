//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 100
#define MAX_EMAILS 1000

typedef struct {
    char name[MAX_NAME_LENGTH];
    char email[MAX_NAME_LENGTH];
} Contact;

void add_contact(Contact *contacts, int *num_contacts) {
    printf("Enter name: ");
    scanf("%s", contacts[*num_contacts].name);
    printf("Enter email: ");
    scanf("%s", contacts[*num_contacts].email);
    (*num_contacts)++;
}

void print_contacts(Contact *contacts, int num_contacts) {
    for (int i = 0; i < num_contacts; i++) {
        printf("%s: %s\n", contacts[i].name, contacts[i].email);
    }
}

void send_email(Contact *contacts, int num_contacts, char *subject, char *message) {
    for (int i = 0; i < num_contacts; i++) {
        printf("Sending email to %s...\n", contacts[i].email);
    }
}

int main() {
    Contact contacts[MAX_EMAILS];
    int num_contacts = 0;

    while (1) {
        printf("\n1. Add contact\n2. Print contacts\n3. Send email\n4. Exit\n");
        int choice;
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                add_contact(contacts, &num_contacts);
                break;
            case 2:
                print_contacts(contacts, num_contacts);
                break;
            case 3:
                char subject[MAX_NAME_LENGTH];
                char message[MAX_NAME_LENGTH];
                printf("Enter subject: ");
                scanf("%s", subject);
                printf("Enter message: ");
                scanf("%s", message);
                send_email(contacts, num_contacts, subject, message);
                break;
            case 4:
                exit(0);
            default:
                printf("Invalid choice\n");
        }
    }

    return 0;
}