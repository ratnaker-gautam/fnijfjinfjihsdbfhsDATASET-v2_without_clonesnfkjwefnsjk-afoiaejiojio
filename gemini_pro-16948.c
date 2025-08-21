//GEMINI-pro DATASET v1.0 Category: Phone Book ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Structure to hold contact information
typedef struct Contact {
    char name[50];
    char phone_number[20];
    struct Contact *next;
} Contact;

// Global variable to hold the head of the linked list of contacts
Contact *head = NULL;

// Function to create a new contact
Contact *create_contact(char *name, char *phone_number) {
    // Allocate memory for the new contact
    Contact *new_contact = (Contact *)malloc(sizeof(Contact));

    // Check if memory allocation was successful
    if (new_contact == NULL) {
        printf("Error: Could not allocate memory for new contact.\n");
        return NULL;
    }

    // Copy the name and phone number into the new contact
    strcpy(new_contact->name, name);
    strcpy(new_contact->phone_number, phone_number);

    // Set the next pointer to NULL
    new_contact->next = NULL;

    // Return the new contact
    return new_contact;
}

// Function to add a contact to the linked list
void add_contact(char *name, char *phone_number) {
    // Create a new contact
    Contact *new_contact = create_contact(name, phone_number);

    // Check if the linked list is empty
    if (head == NULL) {
        // Set the head of the linked list to the new contact
        head = new_contact;
    }
    else {
        // Traverse the linked list until we reach the last contact
        Contact *current_contact = head;
        while (current_contact->next != NULL) {
            current_contact = current_contact->next;
        }

        // Add the new contact to the end of the linked list
        current_contact->next = new_contact;
    }
}

// Function to search for a contact by name
Contact *search_contact_by_name(char *name) {
    // Traverse the linked list until we find the contact with the given name
    Contact *current_contact = head;
    while (current_contact != NULL) {
        if (strcmp(current_contact->name, name) == 0) {
            // Return the contact if we find a match
            return current_contact;
        }

        // Move to the next contact
        current_contact = current_contact->next;
    }

    // Return NULL if we don't find a match
    return NULL;
}

// Function to search for a contact by phone number
Contact *search_contact_by_phone_number(char *phone_number) {
    // Traverse the linked list until we find the contact with the given phone number
    Contact *current_contact = head;
    while (current_contact != NULL) {
        if (strcmp(current_contact->phone_number, phone_number) == 0) {
            // Return the contact if we find a match
            return current_contact;
        }

        // Move to the next contact
        current_contact = current_contact->next;
    }

    // Return NULL if we don't find a match
    return NULL;
}

// Function to delete a contact by name
bool delete_contact_by_name(char *name) {
    // Check if the linked list is empty
    if (head == NULL) {
        printf("Error: The phone book is empty.\n");
        return false;
    }

    // Check if the contact to be deleted is the first contact in the linked list
    if (strcmp(head->name, name) == 0) {
        // Set the head of the linked list to the next contact
        head = head->next;

        // Free the memory allocated for the deleted contact
        free(head);

        // Return true to indicate that the contact was deleted successfully
        return true;
    }

    // Traverse the linked list until we find the contact to be deleted
    Contact *current_contact = head;
    while (current_contact->next != NULL) {
        if (strcmp(current_contact->next->name, name) == 0) {
            // Set the next pointer of the previous contact to the next contact of the contact to be deleted
            current_contact->next = current_contact->next->next;

            // Free the memory allocated for the deleted contact
            free(current_contact->next);

            // Return true to indicate that the contact was deleted successfully
            return true;
        }

        // Move to the next contact
        current_contact = current_contact->next;
    }

    // Return false if we don't find the contact to be deleted
    return false;
}

// Function to print all contacts in the linked list
void print_contacts() {
    // Check if the linked list is empty
    if (head == NULL) {
        printf("Error: The phone book is empty.\n");
        return;
    }

    // Traverse the linked list and print each contact
    Contact *current_contact = head;
    while (current_contact != NULL) {
        printf("%s: %s\n", current_contact->name, current_contact->phone_number);
        current_contact = current_contact->next;
    }
}

// Main function
int main() {
    // Add some contacts to the phone book
    add_contact("John Doe", "555-1212");
    add_contact("Jane Doe", "555-1213");
    add_contact("Bob Smith", "555-1214");
    add_contact("Alice Smith", "555-1215");

    // Print all contacts in the phone book
    printf("All contacts:\n");
    print_contacts();

    // Search for a contact by name
    printf("\nSearching for contact with name \"Jane Doe\":\n");
    Contact *contact = search_contact_by_name("Jane Doe");
    if (contact != NULL) {
        printf("Found contact: %s: %s\n", contact->name, contact->phone_number);
    } else {
        printf("Contact not found.\n");
    }

    // Search for a contact by phone number
    printf("\nSearching for contact with phone number \"555-1214\":\n");
    contact = search_contact_by_phone_number("555-1214");
    if (contact != NULL) {
        printf("Found contact: %s: %s\n", contact->name, contact->phone_number);
    } else {
        printf("Contact not found.\n");
    }

    // Delete a contact by name
    printf("\nDeleting contact with name \"John Doe\":\n");
    bool deleted = delete_contact_by_name("John Doe");
    if (deleted) {
        printf("Contact deleted successfully.\n");
    } else {
        printf("Contact not found.\n");
    }

    // Print all contacts in the phone book after deleting a contact
    printf("\nAll contacts after deleting \"John Doe\":\n");
    print_contacts();

    return 0;
}