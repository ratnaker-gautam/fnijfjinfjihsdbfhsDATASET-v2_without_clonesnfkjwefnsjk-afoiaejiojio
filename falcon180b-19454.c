//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 50
#define MAX_EMAIL_LENGTH 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAIL_LENGTH];
} Contact;

void add_contact(Contact *contacts, int *num_contacts) {
    printf("Enter your name: ");
    scanf("%s", contacts[*num_contacts].name);
    printf("Enter your email: ");
    scanf("%s", contacts[*num_contacts].email);
    (*num_contacts)++;
}

void print_contacts(Contact *contacts, int num_contacts) {
    for (int i = 0; i < num_contacts; i++) {
        printf("%s: %s\n", contacts[i].name, contacts[i].email);
    }
}

void send_email(Contact *contacts, int num_contacts, char *subject, char *body) {
    for (int i = 0; i < num_contacts; i++) {
        printf("Sending email to %s...\n", contacts[i].email);
    }
}

int main() {
    Contact contacts[100];
    int num_contacts = 0;

    while (1) {
        printf("1. Add contact\n2. Print contacts\n3. Send email\n4. Exit\n");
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
            char subject[100] = "Hello from Mailing List Manager!";
            char body[200] = "Dear ";
            for (int i = 0; i < num_contacts; i++) {
                strcat(body, contacts[i].name);
                strcat(body, ",\n");
            }
            strcat(body, "\nBest regards,\nMailing List Manager");
            send_email(contacts, num_contacts, subject, body);
            break;
        case 4:
            exit(0);
        default:
            printf("Invalid choice.\n");
        }
    }

    return 0;
}