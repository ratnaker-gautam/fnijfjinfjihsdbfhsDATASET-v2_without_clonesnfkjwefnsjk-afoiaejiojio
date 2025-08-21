//Code Llama-13B DATASET v1.0 Category: Phone Book ; Style: Cyberpunk
// Cyberpunk Phone Book
#include <stdio.h>
#include <string.h>

// Structures
typedef struct {
    char name[30];
    char phone_number[15];
} Contact;

// Global Variables
Contact contact_list[100];
int contact_count = 0;

// Functions
void add_contact(char* name, char* phone_number) {
    // Check if the contact already exists
    for (int i = 0; i < contact_count; i++) {
        if (strcmp(contact_list[i].name, name) == 0) {
            printf("Contact already exists.\n");
            return;
        }
    }

    // Add the contact
    Contact new_contact;
    strcpy(new_contact.name, name);
    strcpy(new_contact.phone_number, phone_number);
    contact_list[contact_count] = new_contact;
    contact_count++;
}

void remove_contact(char* name) {
    // Check if the contact exists
    for (int i = 0; i < contact_count; i++) {
        if (strcmp(contact_list[i].name, name) == 0) {
            // Remove the contact
            for (int j = i; j < contact_count - 1; j++) {
                contact_list[j] = contact_list[j + 1];
            }
            contact_count--;
            printf("Contact removed.\n");
            return;
        }
    }
    printf("Contact not found.\n");
}

void search_contact(char* name) {
    // Check if the contact exists
    for (int i = 0; i < contact_count; i++) {
        if (strcmp(contact_list[i].name, name) == 0) {
            printf("Name: %s\nPhone Number: %s\n", contact_list[i].name, contact_list[i].phone_number);
            return;
        }
    }
    printf("Contact not found.\n");
}

void list_contacts() {
    // Print all contacts
    for (int i = 0; i < contact_count; i++) {
        printf("%s - %s\n", contact_list[i].name, contact_list[i].phone_number);
    }
}

// Main Function
int main() {
    // Add some initial contacts
    add_contact("John", "123-456-7890");
    add_contact("Jane", "987-654-3210");
    add_contact("Bob", "456-123-7890");

    // Add a new contact
    char name[30];
    char phone_number[15];
    printf("Enter name: ");
    scanf("%s", name);
    printf("Enter phone number: ");
    scanf("%s", phone_number);
    add_contact(name, phone_number);

    // Remove a contact
    char name_to_remove[30];
    printf("Enter name to remove: ");
    scanf("%s", name_to_remove);
    remove_contact(name_to_remove);

    // Search for a contact
    char name_to_search[30];
    printf("Enter name to search: ");
    scanf("%s", name_to_search);
    search_contact(name_to_search);

    // List all contacts
    list_contacts();

    return 0;
}