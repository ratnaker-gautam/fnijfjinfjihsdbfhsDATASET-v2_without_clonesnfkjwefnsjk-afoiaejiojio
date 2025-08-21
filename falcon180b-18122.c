//Falcon-180B DATASET v1.0 Category: Phone Book ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CONTACTS 100
#define MAX_NAME_LENGTH 50
#define MAX_PHONE_LENGTH 15

// Define the contact structure
typedef struct {
    char name[MAX_NAME_LENGTH];
    char phone[MAX_PHONE_LENGTH];
} Contact;

// Function to add a new contact to the phone book
void add_contact(Contact* phone_book, int num_contacts, char* name, char* phone) {
    if (num_contacts >= MAX_CONTACTS) {
        printf("Phone book is full.\n");
        return;
    }

    strcpy(phone_book[num_contacts].name, name);
    strcpy(phone_book[num_contacts].phone, phone);

    num_contacts++;
}

// Function to search for a contact in the phone book
int search_contact(Contact* phone_book, int num_contacts, char* name) {
    for (int i = 0; i < num_contacts; i++) {
        if (strcmp(phone_book[i].name, name) == 0) {
            return i;
        }
    }

    return -1;
}

// Function to display all contacts in the phone book
void display_contacts(Contact* phone_book, int num_contacts) {
    printf("Contacts:\n");
    for (int i = 0; i < num_contacts; i++) {
        printf("%s (%s)\n", phone_book[i].name, phone_book[i].phone);
    }
}

int main() {
    Contact phone_book[MAX_CONTACTS];
    int num_contacts = 0;

    // Add some contacts to the phone book
    add_contact(phone_book, num_contacts, "John Doe", "555-1234");
    add_contact(phone_book, num_contacts, "Jane Smith", "555-5678");

    // Search for a contact
    int index = search_contact(phone_book, num_contacts, "John Doe");
    if (index!= -1) {
        printf("Found contact: %s (%s)\n", phone_book[index].name, phone_book[index].phone);
    } else {
        printf("Contact not found.\n");
    }

    // Display all contacts
    display_contacts(phone_book, num_contacts);

    return 0;
}