//Falcon-180B DATASET v1.0 Category: Phone Book ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Struct for a contact in the phone book
typedef struct {
    char name[50];
    char phone[15];
} Contact;

// Function to add a contact to the phone book
void addContact(Contact phonebook[], int size, int *index, char name[], char phone[]) {
    if (*index >= size) {
        printf("Phone book is full!\n");
        return;
    }
    strcpy(phonebook[*index].name, name);
    strcpy(phonebook[*index].phone, phone);
    (*index)++;
}

// Function to search for a contact in the phone book
int searchContact(Contact phonebook[], int size, char name[]) {
    int i;
    for (i = 0; i < size; i++) {
        if (strcmp(phonebook[i].name, name) == 0) {
            return i;
        }
    }
    return -1; // Contact not found
}

// Function to print the phone book
void printPhonebook(Contact phonebook[], int size) {
    int i;
    for (i = 0; i < size; i++) {
        printf("%s - %s\n", phonebook[i].name, phonebook[i].phone);
    }
}

// Main function
int main() {
    int size = 100; // Maximum size of the phone book
    int index = 0; // Index to keep track of the number of contacts in the phone book
    Contact phonebook[size]; // Array to store the contacts

    // Initialize the phone book
    memset(phonebook, 0, sizeof(phonebook));

    // Add some contacts to the phone book
    addContact(phonebook, size, &index, "John Doe", "123-456-7890");
    addContact(phonebook, size, &index, "Jane Doe", "987-654-3210");
    addContact(phonebook, size, &index, "Bob Smith", "555-555-5555");

    // Print the phone book
    printf("Phone Book:\n");
    printPhonebook(phonebook, index);

    // Search for a contact in the phone book
    int result = searchContact(phonebook, index, "John Doe");
    if (result!= -1) {
        printf("\nContact found at index %d\n", result);
    } else {
        printf("\nContact not found\n");
    }

    return 0;
}