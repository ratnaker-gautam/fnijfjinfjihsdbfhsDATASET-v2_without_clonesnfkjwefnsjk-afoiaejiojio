//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LEN 256
#define MAX_PHONE_LEN 64

typedef struct {
    char name[MAX_NAME_LEN];
    char phone[MAX_PHONE_LEN];
} contact_t;

void add_contact(contact_t *contacts, int num_contacts, const char *name, const char *phone);
void print_contacts(contact_t *contacts, int num_contacts);

int main() {
    contact_t contacts[10];
    int num_contacts = 0;

    // Add some contacts
    add_contact(contacts, num_contacts, "John Doe", "555-1234");
    add_contact(contacts, num_contacts, "Jane Doe", "555-5678");
    add_contact(contacts, num_contacts, "Bob Smith", "555-9012");

    // Print the contacts
    print_contacts(contacts, num_contacts);

    return 0;
}

void add_contact(contact_t *contacts, int num_contacts, const char *name, const char *phone) {
    // Check if there is enough space in the array
    if (num_contacts >= sizeof(contacts) / sizeof(contacts[0])) {
        printf("Error: Maximum number of contacts reached. Please add more memory to the array.\n");
        return;
    }

    // Copy the name and phone number into the current contact
    strcpy(contacts[num_contacts].name, name);
    strcpy(contacts[num_contacts].phone, phone);

    // Increment the number of contacts
    num_contacts++;
}

void print_contacts(contact_t *contacts, int num_contacts) {
    int i;

    for (i = 0; i < num_contacts; i++) {
        printf("%d. %s (%s)\n", i + 1, contacts[i].name, contacts[i].phone);
    }
}