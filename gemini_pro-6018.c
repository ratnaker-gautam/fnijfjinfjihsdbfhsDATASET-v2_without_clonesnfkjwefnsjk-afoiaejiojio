//GEMINI-pro DATASET v1.0 Category: Phone Book ; Style: imaginative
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

// Define the phone book
contact phonebook[MAX_CONTACTS];

// Get the number of contacts in the phone book
int get_num_contacts() {
    int num_contacts = 0;
    for (int i = 0; i < MAX_CONTACTS; i++) {
        if (strlen(phonebook[i].name) > 0) {
            num_contacts++;
        }
    }
    return num_contacts;
}

// Add a contact to the phone book
void add_contact(char *name, char *number) {
    int num_contacts = get_num_contacts();
    if (num_contacts < MAX_CONTACTS) {
        strcpy(phonebook[num_contacts].name, name);
        strcpy(phonebook[num_contacts].number, number);
    } else {
        printf("Phone book is full\n");
    }
}

// Search for a contact in the phone book
int search_contact(char *name) {
    for (int i = 0; i < MAX_CONTACTS; i++) {
        if (strcmp(phonebook[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

// Delete a contact from the phone book
void delete_contact(char *name) {
    int index = search_contact(name);
    if (index >= 0) {
        for (int i = index; i < MAX_CONTACTS - 1; i++) {
            strcpy(phonebook[i].name, phonebook[i + 1].name);
            strcpy(phonebook[i].number, phonebook[i + 1].number);
        }
    } else {
        printf("Contact not found\n");
    }
}

// Print the phone book
void print_phonebook() {
    printf("Phone Book:\n");
    for (int i = 0; i < MAX_CONTACTS; i++) {
        if (strlen(phonebook[i].name) > 0) {
            printf("%s: %s\n", phonebook[i].name, phonebook[i].number);
        }
    }
}

// Main function
int main() {
    // Add some contacts to the phone book
    add_contact("Alice", "555-1212");
    add_contact("Bob", "555-1213");
    add_contact("Carol", "555-1214");

    // Print the phone book
    print_phonebook();

    // Search for a contact
    int index = search_contact("Bob");
    if (index >= 0) {
        printf("Bob's number is %s\n", phonebook[index].number);
    } else {
        printf("Bob not found\n");
    }

    // Delete a contact
    delete_contact("Alice");

    // Print the phone book
    print_phonebook();

    return 0;
}