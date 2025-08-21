//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 50
#define MAX_PHONE_NUMBER_LENGTH 20

// Structure to store contact information
typedef struct {
    char name[MAX_NAME_LENGTH];
    char phoneNumber[MAX_PHONE_NUMBER_LENGTH];
} contact_t;

// Function to read contact information from the user
void readContact(contact_t *contact) {
    printf("Enter name: ");
    fgets(contact->name, MAX_NAME_LENGTH, stdin);
    contact->name[strcspn(contact->name, "\n")] = '\0';

    printf("Enter phone number: ");
    fgets(contact->phoneNumber, MAX_PHONE_NUMBER_LENGTH, stdin);
    contact->phoneNumber[strcspn(contact->phoneNumber, "\n")] = '\0';
}

// Function to print contact information
void printContact(const contact_t *contact) {
    printf("%s\n%s\n", contact->name, contact->phoneNumber);
}

int main() {
    // Create an array to store contact information
    contact_t contacts[5];

    // Initialize the array with default values
    for (int i = 0; i < 5; i++) {
        contacts[i].name[0] = '\0';
        contacts[i].phoneNumber[0] = '\0';
    }

    // Read contact information from the user
    for (int i = 0; i < 5; i++) {
        readContact(&contacts[i]);
    }

    // Print contact information
    for (int i = 0; i < 5; i++) {
        printContact(&contacts[i]);
    }

    return 0;
}