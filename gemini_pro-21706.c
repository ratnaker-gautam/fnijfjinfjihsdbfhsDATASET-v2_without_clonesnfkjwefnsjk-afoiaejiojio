//GEMINI-pro DATASET v1.0 Category: Phone Book ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of contacts
#define MAX_CONTACTS 100

// Define the structure of a contact
typedef struct {
    char name[50];
    char phone_number[20];
} Contact;

// Define the phone book
Contact phone_book[MAX_CONTACTS];

// Get the number of contacts in the phone book
int get_num_contacts() {
    int num_contacts = 0;
    for (int i = 0; i < MAX_CONTACTS; i++) {
        if (strcmp(phone_book[i].name, "") != 0) {
            num_contacts++;
        }
    }
    return num_contacts;
}

// Add a contact to the phone book
void add_contact(char *name, char *phone_number) {
    int num_contacts = get_num_contacts();
    if (num_contacts < MAX_CONTACTS) {
        strcpy(phone_book[num_contacts].name, name);
        strcpy(phone_book[num_contacts].phone_number, phone_number);
    } else {
        printf("Phone book is full!\n");
    }
}

// Search for a contact in the phone book
Contact *search_contact(char *name) {
    for (int i = 0; i < MAX_CONTACTS; i++) {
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
        printf("%s: %s\n", phone_book[i].name, phone_book[i].phone_number);
    }
}

// Main function
int main() {
    // Add some contacts to the phone book
    add_contact("Alice", "123-456-7890");
    add_contact("Bob", "234-567-8901");
    add_contact("Carol", "345-678-9012");

    // Search for a contact in the phone book
    Contact *contact = search_contact("Bob");
    if (contact != NULL) {
        printf("Found contact: %s, %s\n", contact->name, contact->phone_number);
    } else {
        printf("Contact not found!\n");
    }

    // Print the phone book
    print_phone_book();

    return 0;
}