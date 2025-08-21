//GEMINI-pro DATASET v1.0 Category: Phone Book ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to store contact information
typedef struct contact {
    char name[50];
    char phone_number[20];
    char email[50];
} contact_t;

// Function to add a contact to the phone book
void add_contact(contact_t **phone_book, int *num_contacts) {
    // Allocate memory for the new contact
    contact_t *new_contact = malloc(sizeof(contact_t));

    // Get the contact information from the user
    printf("Enter name: ");
    scanf("%s", new_contact->name);
    printf("Enter phone number: ");
    scanf("%s", new_contact->phone_number);
    printf("Enter email: ");
    scanf("%s", new_contact->email);

    // Add the new contact to the phone book
    phone_book[*num_contacts] = new_contact;
    (*num_contacts)++;
}

// Function to search for a contact in the phone book
void search_contact(contact_t **phone_book, int num_contacts) {
    // Get the search term from the user
    char search_term[50];
    printf("Enter search term: ");
    scanf("%s", search_term);

    // Search for the contact
    int found = 0;
    for (int i = 0; i < num_contacts; i++) {
        if (strcmp(phone_book[i]->name, search_term) == 0) {
            // Contact found
            printf("Name: %s\n", phone_book[i]->name);
            printf("Phone number: %s\n", phone_book[i]->phone_number);
            printf("Email: %s\n", phone_book[i]->email);
            found = 1;
            break;
        }
    }

    // If the contact was not found, print an error message
    if (!found) {
        printf("Contact not found.\n");
    }
}

// Function to print the phone book
void print_phone_book(contact_t **phone_book, int num_contacts) {
    // Print the phone book header
    printf("Phone Book:\n");

    // Print the contact information for each contact
    for (int i = 0; i < num_contacts; i++) {
        printf("Name: %s\n", phone_book[i]->name);
        printf("Phone number: %s\n", phone_book[i]->phone_number);
        printf("Email: %s\n\n", phone_book[i]->email);
    }
}

// Main function
int main() {
    // Initialize the phone book
    contact_t **phone_book = malloc(0);
    int num_contacts = 0;

    // Add some sample contacts to the phone book
    add_contact(&phone_book, &num_contacts);
    add_contact(&phone_book, &num_contacts);
    add_contact(&phone_book, &num_contacts);

    // Print the phone book
    print_phone_book(phone_book, num_contacts);

    // Search for a contact in the phone book
    search_contact(phone_book, num_contacts);

    // Free the memory allocated for the phone book
    for (int i = 0; i < num_contacts; i++) {
        free(phone_book[i]);
    }
    free(phone_book);

    return 0;
}