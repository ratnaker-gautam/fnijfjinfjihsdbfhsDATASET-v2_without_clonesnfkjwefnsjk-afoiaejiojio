//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LEN 256
#define MAX_PHONE_LEN 64

// Structure to store contact information
typedef struct {
    char name[MAX_NAME_LEN];
    char phone[MAX_PHONE_LEN];
} contact_t;

// Function to print the contact list
void print_contacts(contact_t *contacts, int count) {
    int i;
    for (i = 0; i < count; i++) {
        printf("%d. %s\n", i + 1, contacts[i].name);
        printf("%d. %s\n", i + 1, contacts[i].phone);
    }
}

// Function to add a new contact
void add_contact(contact_t *contacts, int *count, char *name, char *phone) {
    int i;
    for (i = 0; i < *count; i++) {
        if (strcmp(contacts[i].name, name) == 0) {
            // Contact already exists, do nothing
            return;
        }
    }
    // Contact does not exist, add it to the list
    contacts[*count] = (contact_t) { name, phone };
    (*count)++;
}

int main() {
    contact_t contacts[10];
    int count = 0;

    // Add some contacts
    add_contact(contacts, &count, "John Doe", "555-1234");
    add_contact(contacts, &count, "Jane Doe", "555-5678");
    add_contact(contacts, &count, "Bob Smith", "555-9012");

    // Print the contact list
    print_contacts(contacts, count);

    return 0;
}