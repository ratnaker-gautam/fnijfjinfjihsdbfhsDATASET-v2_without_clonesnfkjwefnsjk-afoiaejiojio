//GEMINI-pro DATASET v1.0 Category: Phone Book ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of contacts and the maximum length of a name or number
#define MAX_CONTACTS 100
#define MAX_NAME_LENGTH 50
#define MAX_NUMBER_LENGTH 20

// Define the structure of a contact
typedef struct contact {
    char name[MAX_NAME_LENGTH];
    char number[MAX_NUMBER_LENGTH];
} contact;

// Define the phone book as an array of contacts
contact phone_book[MAX_CONTACTS];

// Get the number of contacts in the phone book
int get_num_contacts() {
    int num_contacts = 0;
    while (phone_book[num_contacts].name[0] != '\0') {
        num_contacts++;
    }
    return num_contacts;
}

// Add a new contact to the phone book
void add_contact(char *name, char *number) {
    int num_contacts = get_num_contacts();
    if (num_contacts < MAX_CONTACTS) {
        strcpy(phone_book[num_contacts].name, name);
        strcpy(phone_book[num_contacts].number, number);
    } else {
        printf("The phone book is full. Cannot add new contact.\n");
    }
}

// Search for a contact by name
contact *search_contact(char *name) {
    int num_contacts = get_num_contacts();
    for (int i = 0; i < num_contacts; i++) {
        if (strcmp(phone_book[i].name, name) == 0) {
            return &phone_book[i];
        }
    }
    return NULL;
}

// Print the phone book
void print_phone_book() {
    int num_contacts = get_num_contacts();
    for (int i = 0; i < num_contacts; i++) {
        printf("%s: %s\n", phone_book[i].name, phone_book[i].number);
    }
}

// Main function
int main() {
    // Add some contacts to the phone book
    add_contact("Alice", "555-1212");
    add_contact("Bob", "555-1213");
    add_contact("Charlie", "555-1214");

    // Print the phone book
    print_phone_book();

    // Search for a contact by name
    contact *contact = search_contact("Bob");
    if (contact != NULL) {
        printf("Found contact: %s: %s\n", contact->name, contact->number);
    } else {
        printf("Contact not found.\n");
    }

    return 0;
}