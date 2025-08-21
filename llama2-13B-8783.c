//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 20
#define MAX_PHONE_NUMBER_LENGTH 10

// Structure to store contact information
typedef struct {
    char name[MAX_NAME_LENGTH];
    char phoneNumber[MAX_PHONE_NUMBER_LENGTH];
} Contact;

// Function to read contact information from a file
Contact readContactFromFile(char *filename) {
    // Open the file in read mode
    FILE *file = fopen(filename, "r");

    // Check if the file is empty
    if (feof(file)) {
        return; // Return an empty contact struct
    }

    // Read the name and phone number from the file
    char name[MAX_NAME_LENGTH];
    char phoneNumber[MAX_PHONE_NUMBER_LENGTH];
    fscanf(file, "%s %s", name, phoneNumber);

    // Create a new contact struct and return it
    Contact contact = {name, phoneNumber};
    return contact;
}

// Function to write contact information to a file
void writeContactToFile(char *filename, Contact contact) {
    // Open the file in write mode
    FILE *file = fopen(filename, "w");

    // Write the name and phone number to the file
    fprintf(file, "%s %s", contact.name, contact.phoneNumber);

    // Close the file
    fclose(file);
}

int main() {
    // Create a new contact struct
    Contact contact = {"Alice", "555-1234"};

    // Write the contact information to a file
    writeContactToFile("alice.txt", contact);

    // Read the contact information from the file
    Contact readContact = readContactFromFile("alice.txt");

    // Print the read contact information
    printf("Read contact information: %s %s\n", readContact.name, readContact.phoneNumber);

    return 0;
}