//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LEN 100
#define MAX_EMAIL_LEN 100
#define MAX_SUBJECTS 100
#define MAX_BODY 1000

typedef struct {
    char name[MAX_NAME_LEN];
    char email[MAX_EMAIL_LEN];
} contact;

typedef struct {
    char subject[MAX_SUBJECTS];
    char body[MAX_BODY];
} email;

void add_contact(contact* contacts, int num_contacts, char* name, char* email) {
    for (int i = 0; i < num_contacts; i++) {
        if (strcmp(contacts[i].email, email) == 0) {
            printf("Contact already exists.\n");
            return;
        }
    }
    strcpy(contacts[num_contacts].name, name);
    strcpy(contacts[num_contacts].email, email);
    num_contacts++;
}

void remove_contact(contact* contacts, int* num_contacts, char* email) {
    for (int i = 0; i < *num_contacts; i++) {
        if (strcmp(contacts[i].email, email) == 0) {
            for (int j = i; j < *num_contacts - 1; j++) {
                strcpy(contacts[j].name, contacts[j + 1].name);
                strcpy(contacts[j].email, contacts[j + 1].email);
            }
            (*num_contacts)--;
            break;
        }
    }
}

void send_email(contact* contacts, int num_contacts, char* subject, char* body) {
    printf("Sending email...\n");
    for (int i = 0; i < num_contacts; i++) {
        printf("Sending to %s...\n", contacts[i].name);
    }
}

int main() {
    contact contacts[100];
    int num_contacts = 0;

    add_contact(contacts, num_contacts, "John Doe", "johndoe@example.com");
    add_contact(contacts, num_contacts, "Jane Doe", "janedoe@example.com");

    remove_contact(contacts, &num_contacts, "johndoe@example.com");

    send_email(contacts, num_contacts, "Hello", "How are you?");

    return 0;
}