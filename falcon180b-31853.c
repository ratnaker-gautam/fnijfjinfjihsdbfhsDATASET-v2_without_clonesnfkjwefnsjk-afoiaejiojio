//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: thoughtful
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

void remove_contact(contact* contacts, int* num_contacts, char* email) {
    int i;
    for (i = 0; i < *num_contacts; i++) {
        if (strcmp(contacts[i].email, email) == 0) {
            memmove(&contacts[i], &contacts[i+1], (*num_contacts - i - 1) * sizeof(contact));
            (*num_contacts)--;
            return;
        }
    }
    printf("Contact not found.\n");
}

void send_email(contact* contacts, int num_contacts, char* subject, char* body) {
    int i;
    for (i = 0; i < num_contacts; i++) {
        printf("Sending email to %s (%s)...\n", contacts[i].name, contacts[i].email);
    }
}

int main() {
    contact contacts[10];
    int num_contacts = 0;

    add_contact(contacts, num_contacts, "John Doe", "johndoe@example.com");
    add_contact(contacts, num_contacts, "Jane Smith", "janesmith@example.com");

    send_email(contacts, num_contacts, "Test Email", "Hello World!");

    remove_contact(contacts, &num_contacts, "johndoe@example.com");

    send_email(contacts, num_contacts, "Another Test Email", "Hello Again!");

    return 0;
}