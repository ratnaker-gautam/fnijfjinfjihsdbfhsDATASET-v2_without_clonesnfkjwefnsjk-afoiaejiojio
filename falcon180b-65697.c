//Falcon-180B DATASET v1.0 Category: Phone Book ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 1000 // maximum number of entries in phone book

// structure to store contact information
typedef struct {
    char name[50];
    char phone[20];
} Contact;

// function to add a new contact to phone book
void add_contact(Contact phonebook[], int n, char name[], char phone[]) {
    if (n >= MAX_ENTRIES) {
        printf("Phone book is full!\n");
        return;
    }

    // copy contact information to phone book
    strcpy(phonebook[n].name, name);
    strcpy(phonebook[n].phone, phone);

    // increment number of contacts
    n++;
}

// function to search for a contact in phone book
int search_contact(Contact phonebook[], int n, char name[]) {
    int i;

    // iterate through phone book and compare names
    for (i = 0; i < n; i++) {
        if (strcmp(phonebook[i].name, name) == 0) {
            // contact found, return index
            return i;
        }
    }

    // contact not found, return -1
    return -1;
}

// function to display all contacts in phone book
void display_contacts(Contact phonebook[], int n) {
    int i;

    // iterate through phone book and display contact information
    for (i = 0; i < n; i++) {
        printf("%s - %s\n", phonebook[i].name, phonebook[i].phone);
    }
}

int main() {
    Contact phonebook[MAX_ENTRIES];
    int n = 0; // number of contacts in phone book

    // initialize phone book with default contact
    strcpy(phonebook[n].name, "John Doe");
    strcpy(phonebook[n].phone, "555-1234");
    n++;

    // add more contacts
    add_contact(phonebook, n, "Jane Doe", "555-5678");
    add_contact(phonebook, n, "Bob Smith", "555-9012");

    // display all contacts
    printf("Phone book:\n");
    display_contacts(phonebook, n);

    // search for a contact
    int index = search_contact(phonebook, n, "Bob Smith");
    if (index!= -1) {
        printf("Found contact: %s - %s\n", phonebook[index].name, phonebook[index].phone);
    } else {
        printf("Contact not found.\n");
    }

    return 0;
}