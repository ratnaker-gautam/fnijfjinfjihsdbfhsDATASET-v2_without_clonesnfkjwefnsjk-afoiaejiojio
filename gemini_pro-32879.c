//GEMINI-pro DATASET v1.0 Category: Phone Book ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of contacts
#define MAX_CONTACTS 100

// Define the structure of a contact
typedef struct contact {
    char name[50];
    char phone_number[20];
    char email[50];
} contact;

// Define the phone book
contact phone_book[MAX_CONTACTS];

// Define the number of contacts in the phone book
int num_contacts = 0;

// Function to add a contact to the phone book
void add_contact(char *name, char *phone_number, char *email) {
    // Check if the phone book is full
    if (num_contacts == MAX_CONTACTS) {
        printf("The phone book is full! Please delete some contacts before adding more.\n");
        return;
    }

    // Copy the contact information into the phone book
    strcpy(phone_book[num_contacts].name, name);
    strcpy(phone_book[num_contacts].phone_number, phone_number);
    strcpy(phone_book[num_contacts].email, email);

    // Increment the number of contacts in the phone book
    num_contacts++;
}

// Function to delete a contact from the phone book
void delete_contact(char *name) {
    // Find the contact in the phone book
    int i;
    for (i = 0; i < num_contacts; i++) {
        if (strcmp(phone_book[i].name, name) == 0) {
            break;
        }
    }

    // Check if the contact was found
    if (i == num_contacts) {
        printf("The contact %s was not found in the phone book.\n", name);
        return;
    }

    // Shift the contacts down to fill the gap
    for (i = i + 1; i < num_contacts; i++) {
        phone_book[i - 1] = phone_book[i];
    }

    // Decrement the number of contacts in the phone book
    num_contacts--;
}

// Function to search for a contact in the phone book
void search_contact(char *name) {
    // Find the contact in the phone book
    int i;
    for (i = 0; i < num_contacts; i++) {
        if (strcmp(phone_book[i].name, name) == 0) {
            break;
        }
    }

    // Check if the contact was found
    if (i == num_contacts) {
        printf("The contact %s was not found in the phone book.\n", name);
        return;
    }

    // Print the contact information
    printf("Name: %s\n", phone_book[i].name);
    printf("Phone number: %s\n", phone_book[i].phone_number);
    printf("Email: %s\n", phone_book[i].email);
}

// Function to print the phone book
void print_phone_book() {
    // Print the header
    printf("================================================================================\n");
    printf("| Name | Phone Number | Email |                                               \n");
    printf("--------------------------------------------------------------------------------\n");

    // Print the contacts
    int i;
    for (i = 0; i < num_contacts; i++) {
        printf("| %-20s | %-20s | %-30s |                                               \n", phone_book[i].name, phone_book[i].phone_number, phone_book[i].email);
    }

    // Print the footer
    printf("================================================================================\n");
}

// Main function
int main() {
    // Add some contacts to the phone book
    add_contact("Homer Simpson", "555-1212", "homer.simpson@springfield.com");
    add_contact("Marge Simpson", "555-1213", "marge.simpson@springfield.com");
    add_contact("Bart Simpson", "555-1214", "bart.simpson@springfield.com");
    add_contact("Lisa Simpson", "555-1215", "lisa.simpson@springfield.com");
    add_contact("Maggie Simpson", "555-1216", "maggie.simpson@springfield.com");

    // Print the phone book
    print_phone_book();

    // Search for a contact
    search_contact("Homer Simpson");

    // Delete a contact
    delete_contact("Bart Simpson");

    // Print the phone book again
    print_phone_book();

    return 0;
}