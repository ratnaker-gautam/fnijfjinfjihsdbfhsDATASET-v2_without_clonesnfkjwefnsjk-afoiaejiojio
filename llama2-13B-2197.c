//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 256
#define MAX_PHONE_NUMBER_LENGTH 32

// Define a struct to store contact information
struct contact {
    char name[MAX_NAME_LENGTH];
    char phoneNumber[MAX_PHONE_NUMBER_LENGTH];
};

// Define an array to store contacts
struct contact contacts[10];

// Function to read contact information from the user
void readContact(int index) {
    printf("Enter contact %d's name: ", index + 1);
    fgets(contacts[index].name, MAX_NAME_LENGTH, stdin);
    contacts[index].name[strcspn(contacts[index].name, "\n")] = 0; // Remove newline character

    printf("Enter contact %d's phone number: ", index + 1);
    fgets(contacts[index].phoneNumber, MAX_PHONE_NUMBER_LENGTH, stdin);
    contacts[index].phoneNumber[strcspn(contacts[index].phoneNumber, "\n")] = 0; // Remove newline character
}

// Function to display all contacts
void displayContacts() {
    int i;
    for (i = 0; i < 10; i++) {
        printf("Contact %d: %s %s\n", i + 1, contacts[i].name, contacts[i].phoneNumber);
    }
}

int main() {
    int i, j;

    // Initialize the array with default values
    for (i = 0; i < 10; i++) {
        strcpy(contacts[i].name, "Default Name");
        strcpy(contacts[i].phoneNumber, "Default Phone Number");
    }

    // Display the default values
    displayContacts();

    // Read contact information from the user
    for (i = 0; i < 10; i++) {
        readContact(i);
    }

    // Display all contacts again
    displayContacts();

    return 0;
}