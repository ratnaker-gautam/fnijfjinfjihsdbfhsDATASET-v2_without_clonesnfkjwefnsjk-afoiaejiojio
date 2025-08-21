//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

typedef struct {
    char name[MAX_SIZE];
    char email[MAX_SIZE];
} Contact;

void add_contact(Contact* contacts, int num_contacts, char* name, char* email) {
    for (int i = 0; i < num_contacts; i++) {
        if (strcmp(contacts[i].name, name) == 0) {
            strcpy(contacts[i].email, email);
            return;
        }
    }
    strcpy(contacts[num_contacts].name, name);
    strcpy(contacts[num_contacts].email, email);
    num_contacts++;
}

void remove_contact(Contact* contacts, int* num_contacts, char* name) {
    for (int i = 0; i < *num_contacts; i++) {
        if (strcmp(contacts[i].name, name) == 0) {
            for (int j = i; j < (*num_contacts) - 1; j++) {
                strcpy(contacts[j].name, contacts[j+1].name);
                strcpy(contacts[j].email, contacts[j+1].email);
            }
            (*num_contacts)--;
            return;
        }
    }
}

void print_contacts(Contact* contacts, int num_contacts) {
    for (int i = 0; i < num_contacts; i++) {
        printf("Name: %s\nEmail: %s\n", contacts[i].name, contacts[i].email);
    }
}

int main() {
    Contact contacts[MAX_SIZE];
    int num_contacts = 0;

    add_contact(contacts, num_contacts, "John Doe", "johndoe@example.com");
    add_contact(contacts, num_contacts, "Jane Doe", "janedoe@example.com");

    print_contacts(contacts, num_contacts);

    remove_contact(contacts, &num_contacts, "John Doe");

    print_contacts(contacts, num_contacts);

    return 0;
}