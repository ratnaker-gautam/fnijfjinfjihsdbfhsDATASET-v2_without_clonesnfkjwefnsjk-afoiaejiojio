//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CONTACTS 100
#define MAX_NAME_LENGTH 256
#define MAX_PHONE_NUMBER_LENGTH 20

// Structure to store a contact's name and phone number
typedef struct {
    char name[MAX_NAME_LENGTH];
    char phone_number[MAX_PHONE_NUMBER_LENGTH];
} contact_t;

// Array to store the contacts
contact_t contacts[MAX_CONTACTS];
int num_contacts = 0;

// Function to add a new contact
void add_contact(char *name, char *phone_number) {
    if (num_contacts >= MAX_CONTACTS) {
        printf("Error: Maximum number of contacts reached.\n");
        return;
    }

    strcpy(contacts[num_contacts].name, name);
    strcpy(contacts[num_contacts].phone_number, phone_number);
    num_contacts++;
}

// Function to remove a contact
void remove_contact(int index) {
    if (index < 0 || index >= num_contacts) {
        printf("Error: Invalid index\n");
        return;
    }

    memmove(contacts + index, contacts + index + 1,
            (num_contacts - index - 1) * sizeof(contact_t));
    num_contacts--;
}

// Function to search for a contact
int search_contact(char *name) {
    int i;

    for (i = 0; i < num_contacts; i++) {
        if (strcmp(contacts[i].name, name) == 0) {
            return i;
        }
    }

    return -1;
}

int main() {
    char name[MAX_NAME_LENGTH];
    char phone_number[MAX_PHONE_NUMBER_LENGTH];

    // Add some sample contacts
    add_contact("John Doe", "555-1234");
    add_contact("Jane Doe", "555-5678");
    add_contact("Bob Smith", "555-9012");

    // Search for a contact
    if (search_contact("Jane Doe") == 1) {
        printf("Found Jane Doe with phone number 555-5678\n");
    } else {
        printf("Did not find Jane Doe\n");
    }

    // Remove a contact
    remove_contact(1);

    // Search for the remaining contacts
    for (int i = 0; i < num_contacts; i++) {
        printf("%d: %s %s\n", i, contacts[i].name, contacts[i].phone_number);
    }

    return 0;
}