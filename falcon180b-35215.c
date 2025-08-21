//Falcon-180B DATASET v1.0 Category: Database querying ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LEN 100
#define MAX_PHONE_LEN 15
#define MAX_EMAIL_LEN 100
#define MAX_ADDRESS_LEN 200

typedef struct {
    char name[MAX_NAME_LEN];
    char phone[MAX_PHONE_LEN];
    char email[MAX_EMAIL_LEN];
    char address[MAX_ADDRESS_LEN];
} contact;

void add_contact(contact* contacts, int num_contacts, char* name, char* phone, char* email, char* address) {
    contacts[num_contacts].name[0] = '\0';
    contacts[num_contacts].phone[0] = '\0';
    contacts[num_contacts].email[0] = '\0';
    contacts[num_contacts].address[0] = '\0';
    strncpy(contacts[num_contacts].name, name, MAX_NAME_LEN);
    strncpy(contacts[num_contacts].phone, phone, MAX_PHONE_LEN);
    strncpy(contacts[num_contacts].email, email, MAX_EMAIL_LEN);
    strncpy(contacts[num_contacts].address, address, MAX_ADDRESS_LEN);
}

int main() {
    contact contacts[100];
    int num_contacts = 0;

    add_contact(contacts, num_contacts, "John Doe", "555-1234", "johndoe@example.com", "123 Main St");
    add_contact(contacts, num_contacts, "Jane Smith", "555-5678", "janesmith@example.com", "456 Elm St");
    add_contact(contacts, num_contacts, "Bob Johnson", "555-9012", "bobjohnson@example.com", "789 Maple St");

    char search_name[MAX_NAME_LEN];
    printf("Enter a name to search for: ");
    scanf("%s", search_name);

    int found_contact = 0;
    for (int i = 0; i < num_contacts; i++) {
        if (strcasecmp(contacts[i].name, search_name) == 0) {
            printf("Found contact:\n");
            printf("Name: %s\n", contacts[i].name);
            printf("Phone: %s\n", contacts[i].phone);
            printf("Email: %s\n", contacts[i].email);
            printf("Address: %s\n\n", contacts[i].address);
            found_contact = 1;
        }
    }

    if (!found_contact) {
        printf("No contact found with that name.\n");
    }

    return 0;
}