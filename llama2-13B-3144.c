//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: cheerful
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Define a struct to hold contact information
typedef struct {
    char name[50]; // Name of the contact
    char number[20]; // Phone number of the contact
} contact_t;

// Define an array to store all contacts
contact_t contacts[10];

// Function to read contact information from the user
void read_contacts() {
    int i = 0;
    printf("Enter contact information:\n");
    while (i < 10) {
        printf("Name: ");
        fgets(contacts[i].name, 50, stdin);
        printf("Number: ");
        fgets(contacts[i].number, 20, stdin);
        i++;
    }
}

// Function to print all contacts
void print_contacts() {
    int i = 0;
    printf("Contacts:\n");
    while (i < 10) {
        printf("Name: %s\n", contacts[i].name);
        printf("Number: %s\n", contacts[i].number);
        i++;
    }
}

int main() {
    // Initialize the array with some sample contacts
    read_contacts();

    // Print the contacts
    print_contacts();

    // Add a new contact
    printf("Add a new contact: ");
    fgets(contacts[10].name, 50, stdin);
    fgets(contacts[10].number, 20, stdin);
    print_contacts();

    // Remove a contact
    printf("Remove a contact: ");
    int remove_index = 0;
    while (remove_index < 10) {
        printf("Index %d: %s %s\n", remove_index, contacts[remove_index].name, contacts[remove_index].number);
        if (strcmp(contacts[remove_index].name, "John Doe") == 0) {
            // Remove the contact at the given index
            memmove(contacts + remove_index, contacts + remove_index + 1, (10 - remove_index) * sizeof(contact_t));
            print_contacts();
            break;
        }
        remove_index++;
    }

    return 0;
}