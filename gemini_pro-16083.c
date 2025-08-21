//GEMINI-pro DATASET v1.0 Category: Phone Book ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of contacts in the phone book
#define MAX_CONTACTS 100

// Define the structure of a contact in the phone book
typedef struct contact {
    char name[50];
    char phone_number[20];
    char email_address[50];
} contact;

// Define the phone book as an array of contacts
contact phone_book[MAX_CONTACTS];

// Initialize the phone book with some sample data
void initialize_phone_book() {
    strcpy(phone_book[0].name, "John Smith");
    strcpy(phone_book[0].phone_number, "555-123-4567");
    strcpy(phone_book[0].email_address, "john.smith@example.com");

    strcpy(phone_book[1].name, "Jane Doe");
    strcpy(phone_book[1].phone_number, "555-234-5678");
    strcpy(phone_book[1].email_address, "jane.doe@example.com");

    strcpy(phone_book[2].name, "Bill Jones");
    strcpy(phone_book[2].phone_number, "555-345-6789");
    strcpy(phone_book[2].email_address, "bill.jones@example.com");
}

// Add a new contact to the phone book
void add_contact(char *name, char *phone_number, char *email_address) {
    // Find the first empty slot in the phone book
    int i;
    for (i = 0; i < MAX_CONTACTS; i++) {
        if (phone_book[i].name[0] == '\0') {
            break;
        }
    }

    // If there is no empty slot, then the phone book is full
    if (i == MAX_CONTACTS) {
        printf("The phone book is full. Cannot add new contact.\n");
        return;
    }

    // Add the new contact to the phone book
    strcpy(phone_book[i].name, name);
    strcpy(phone_book[i].phone_number, phone_number);
    strcpy(phone_book[i].email_address, email_address);

    printf("Contact added successfully.\n");
}

// Delete a contact from the phone book
void delete_contact(char *name) {
    // Find the contact to be deleted
    int i;
    for (i = 0; i < MAX_CONTACTS; i++) {
        if (strcmp(phone_book[i].name, name) == 0) {
            break;
        }
    }

    // If the contact was not found, then print an error message
    if (i == MAX_CONTACTS) {
        printf("Contact not found. Cannot delete contact.\n");
        return;
    }

    // Delete the contact from the phone book
    phone_book[i].name[0] = '\0';
    phone_book[i].phone_number[0] = '\0';
    phone_book[i].email_address[0] = '\0';

    printf("Contact deleted successfully.\n");
}

// Search for a contact in the phone book
void search_contact(char *name) {
    // Find the contact to be searched
    int i;
    for (i = 0; i < MAX_CONTACTS; i++) {
        if (strcmp(phone_book[i].name, name) == 0) {
            break;
        }
    }

    // If the contact was not found, then print an error message
    if (i == MAX_CONTACTS) {
        printf("Contact not found.\n");
        return;
    }

    // Print the contact information
    printf("Name: %s\n", phone_book[i].name);
    printf("Phone number: %s\n", phone_book[i].phone_number);
    printf("Email address: %s\n", phone_book[i].email_address);
}

// Print the entire phone book
void print_phone_book() {
    // Print the header of the phone book
    printf("***********************************************************************************\n");
    printf("*                                  Phone Book                                 *\n");
    printf("***********************************************************************************\n");

    // Print the contacts in the phone book
    int i;
    for (i = 0; i < MAX_CONTACTS; i++) {
        if (phone_book[i].name[0] != '\0') {
            printf("%-20s  %-15s  %-30s\n", phone_book[i].name, phone_book[i].phone_number, phone_book[i].email_address);
        }
    }

    // Print the footer of the phone book
    printf("***********************************************************************************\n");
}

// Get a string from the user
char *get_string(char *prompt) {
    char *str = (char *)malloc(100);
    printf("%s", prompt);
    scanf("%s", str);
    return str;
}

// Get a number from the user
int get_number(char *prompt) {
    int num;
    printf("%s", prompt);
    scanf("%d", &num);
    return num;
}

// Main function
int main() {
    // Initialize the phone book
    initialize_phone_book();

    // Get the user's choice
    int choice;
    do {
        printf("1. Add a contact\n");
        printf("2. Delete a contact\n");
        printf("3. Search for a contact\n");
        printf("4. Print the phone book\n");
        printf("5. Quit\n");
        printf("Enter your choice: ");
        choice = get_number("");

        // Perform the user's choice
        switch (choice) {
            case 1:
                add_contact(get_string("Enter the name: "), get_string("Enter the phone number: "), get_string("Enter the email address: "));
                break;
            case 2:
                delete_contact(get_string("Enter the name: "));
                break;
            case 3:
                search_contact(get_string("Enter the name: "));
                break;
            case 4:
                print_phone_book();
                break;
            case 5:
                printf("Goodbye!\n");
                break;
            default:
                printf("Invalid choice. Please enter a number between 1 and 5.\n");
        }
    } while (choice != 5);

    return 0;
}