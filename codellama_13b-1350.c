//Code Llama-13B DATASET v1.0 Category: Phone Book ; Style: surrealist
/*
 * A surrealist phone book program
 *
 * Created by: [Your Name]
 * Date: [Today's Date]
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 30
#define MAX_PHONE_LENGTH 15

struct contact {
    char name[MAX_NAME_LENGTH];
    char phone[MAX_PHONE_LENGTH];
};

void add_contact(struct contact *contacts, int *num_contacts, char *name, char *phone) {
    strcpy(contacts[*num_contacts].name, name);
    strcpy(contacts[*num_contacts].phone, phone);
    *num_contacts += 1;
}

void search_contact(struct contact *contacts, int num_contacts, char *name) {
    for (int i = 0; i < num_contacts; i++) {
        if (strcmp(contacts[i].name, name) == 0) {
            printf("Found contact: %s - %s\n", contacts[i].name, contacts[i].phone);
            return;
        }
    }
    printf("Contact not found\n");
}

void delete_contact(struct contact *contacts, int *num_contacts, char *name) {
    for (int i = 0; i < *num_contacts; i++) {
        if (strcmp(contacts[i].name, name) == 0) {
            for (int j = i; j < *num_contacts - 1; j++) {
                contacts[j] = contacts[j + 1];
            }
            *num_contacts -= 1;
            return;
        }
    }
    printf("Contact not found\n");
}

int main() {
    struct contact contacts[100];
    int num_contacts = 0;

    add_contact(contacts, &num_contacts, "Alice", "555-1234");
    add_contact(contacts, &num_contacts, "Bob", "555-5678");
    add_contact(contacts, &num_contacts, "Charlie", "555-9012");

    search_contact(contacts, num_contacts, "Alice");
    delete_contact(contacts, &num_contacts, "Bob");
    search_contact(contacts, num_contacts, "Bob");

    return 0;
}