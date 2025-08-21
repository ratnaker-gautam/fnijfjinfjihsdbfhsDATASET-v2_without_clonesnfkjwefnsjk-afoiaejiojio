//GEMINI-pro DATASET v1.0 Category: Phone Book ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of contacts
#define MAX_CONTACTS 100

// Define the structure of a contact
typedef struct contact {
    char name[50];
    char number[20];
} contact;

// Define the phone book as an array of contacts
contact phone_book[MAX_CONTACTS];

// Initialize the phone book with some sample data
void initialize_phone_book() {
    strcpy(phone_book[0].name, "John Doe");
    strcpy(phone_book[0].number, "123-456-7890");
    strcpy(phone_book[1].name, "Jane Doe");
    strcpy(phone_book[1].number, "123-456-7891");
    strcpy(phone_book[2].name, "John Smith");
    strcpy(phone_book[2].number, "123-456-7892");
}

// Add a new contact to the phone book
void add_contact(char *name, char *number) {
    // Check if the phone book is full
    if (phone_book[MAX_CONTACTS - 1].name[0] != '\0') {
        printf("Phone book is full!\n");
        return;
    }

    // Find the first empty slot in the phone book
    int i;
    for (i = 0; i < MAX_CONTACTS; i++) {
        if (phone_book[i].name[0] == '\0') {
            break;
        }
    }

    // Add the new contact to the empty slot
    strcpy(phone_book[i].name, name);
    strcpy(phone_book[i].number, number);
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

    // If the contact was not found, print an error message
    if (i == MAX_CONTACTS) {
        printf("Contact not found!\n");
        return;
    }

    // Delete the contact by setting its name and number to empty strings
    strcpy(phone_book[i].name, "");
    strcpy(phone_book[i].number, "");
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

    // If the contact was not found, print an error message
    if (i == MAX_CONTACTS) {
        printf("Contact not found!\n");
        return;
    }

    // Print the contact's name and number
    printf("%s: %s\n", phone_book[i].name, phone_book[i].number);
}

// Print all the contacts in the phone book
void print_phone_book() {
    // Iterate over the phone book and print each contact
    int i;
    for (i = 0; i < MAX_CONTACTS; i++) {
        if (phone_book[i].name[0] != '\0') {
            printf("%s: %s\n", phone_book[i].name, phone_book[i].number);
        }
    }
}

// Get a string from the user
char *get_string(char *prompt) {
    char *str = NULL;
    size_t len = 0;
    printf("%s", prompt);
    getline(&str, &len, stdin);
    str[strlen(str) - 1] = '\0';  // Remove the newline character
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
        printf("4. Print all contacts\n");
        printf("5. Exit\n");
        choice = get_number("Enter your choice: ");

        // Perform the selected action
        switch (choice) {
            case 1:
                add_contact(get_string("Enter the contact's name: "),
                            get_string("Enter the contact's number: "));
                break;
            case 2:
                delete_contact(get_string("Enter the contact's name: "));
                break;
            case 3:
                search_contact(get_string("Enter the contact's name: "));
                break;
            case 4:
                print_phone_book();
                break;
            case 5:
                break;
            default:
                printf("Invalid choice!\n");
        }
    } while (choice != 5);

    return 0;
}