//Falcon-180B DATASET v1.0 Category: Phone Book ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CONTACTS 100

// Define the structure of a contact
typedef struct {
    char name[50];
    char phone_number[15];
} contact_t;

// Function to add a contact to the phone book
void add_contact(contact_t *phone_book, int num_contacts, char *name, char *phone_number) {
    if (num_contacts >= MAX_CONTACTS) {
        printf("Phone book is full.\n");
        return;
    }

    strcpy(phone_book[num_contacts].name, name);
    strcpy(phone_book[num_contacts].phone_number, phone_number);

    num_contacts++;
}

// Function to search for a contact in the phone book
int search_contact(contact_t *phone_book, int num_contacts, char *name) {
    for (int i = 0; i < num_contacts; i++) {
        if (strcmp(phone_book[i].name, name) == 0) {
            return i;
        }
    }

    return -1;
}

// Function to print the phone book
void print_phone_book(contact_t *phone_book, int num_contacts) {
    printf("Phone Book:\n");
    printf("=================\n");

    for (int i = 0; i < num_contacts; i++) {
        printf("%d. %s - %s\n", i+1, phone_book[i].name, phone_book[i].phone_number);
    }
}

int main() {
    contact_t phone_book[MAX_CONTACTS];
    int num_contacts = 0;

    // Initialize the phone book
    for (int i = 0; i < MAX_CONTACTS; i++) {
        strcpy(phone_book[i].name, "");
        strcpy(phone_book[i].phone_number, "");
    }

    // Example usage
    add_contact(phone_book, num_contacts, "Alice", "123-4567");
    add_contact(phone_book, num_contacts, "Bob", "987-6543");
    add_contact(phone_book, num_contacts, "Charlie", "555-4321");

    printf("Added 3 contacts to the phone book.\n");

    int search_result = search_contact(phone_book, num_contacts, "Bob");

    if (search_result == -1) {
        printf("Contact not found.\n");
    } else {
        printf("Found contact at position %d:\n", search_result+1);
        print_phone_book(phone_book, num_contacts);
    }

    return 0;
}