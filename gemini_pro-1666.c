//GEMINI-pro DATASET v1.0 Category: Phone Book ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to store contact information
typedef struct Contact {
    char name[50];
    char phone[20];
    char email[50];
} Contact;

// Function to initialize the phone book
void initPhoneBook(Contact phoneBook[], int size) {
    for (int i = 0; i < size; i++) {
        strcpy(phoneBook[i].name, "");
        strcpy(phoneBook[i].phone, "");
        strcpy(phoneBook[i].email, "");
    }
}

// Function to add a contact to the phone book
void addContact(Contact phoneBook[], int size) {
    // Get the contact information from the user
    printf("Enter the contact's name: ");
    scanf("%s", phoneBook[size].name);
    printf("Enter the contact's phone number: ");
    scanf("%s", phoneBook[size].phone);
    printf("Enter the contact's email address: ");
    scanf("%s", phoneBook[size].email);
}

// Function to search for a contact in the phone book
int searchContact(Contact phoneBook[], int size, char *name) {
    // Linear search for the contact
    for (int i = 0; i < size; i++) {
        if (strcmp(phoneBook[i].name, name) == 0) {
            return i;
        }
    }
    // Contact not found
    return -1;
}

// Function to print the phone book
void printPhoneBook(Contact phoneBook[], int size) {
    // Print the header
    printf("%-20s %-20s %-30s\n", "Name", "Phone", "Email");
    // Print the contacts
    for (int i = 0; i < size; i++) {
        printf("%-20s %-20s %-30s\n", phoneBook[i].name, phoneBook[i].phone, phoneBook[i].email);
    }
}

// Function to sort the phone book by name
void sortPhoneBook(Contact phoneBook[], int size) {
    // Bubble sort the phone book
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (strcmp(phoneBook[j].name, phoneBook[j + 1].name) > 0) {
                Contact temp = phoneBook[j];
                phoneBook[j] = phoneBook[j + 1];
                phoneBook[j + 1] = temp;
            }
        }
    }
}

// Function to delete a contact from the phone book
void deleteContact(Contact phoneBook[], int size, char *name) {
    // Find the contact in the phone book
    int index = searchContact(phoneBook, size, name);
    // If the contact is found, delete it
    if (index != -1) {
        for (int i = index; i < size - 1; i++) {
            phoneBook[i] = phoneBook[i + 1];
        }
    }
}

// Main function
int main() {
    // Initialize the phone book
    Contact phoneBook[100];
    initPhoneBook(phoneBook, 100);

    // Add some contacts to the phone book
    addContact(phoneBook, 0);
    addContact(phoneBook, 1);
    addContact(phoneBook, 2);

    // Search for a contact in the phone book
    char name[50];
    printf("Enter the name of the contact you want to search for: ");
    scanf("%s", name);
    int index = searchContact(phoneBook, 100, name);
    if (index != -1) {
        printf("Contact found:\n");
        printf("%-20s %-20s %-30s\n", phoneBook[index].name, phoneBook[index].phone, phoneBook[index].email);
    } else {
        printf("Contact not found.\n");
    }

    // Print the phone book
    printf("\nPhone book:\n");
    printPhoneBook(phoneBook, 100);

    // Sort the phone book by name
    sortPhoneBook(phoneBook, 100);

    // Print the sorted phone book
    printf("\nSorted phone book:\n");
    printPhoneBook(phoneBook, 100);

    // Delete a contact from the phone book
    printf("\nEnter the name of the contact you want to delete: ");
    scanf("%s", name);
    deleteContact(phoneBook, 100, name);

    // Print the updated phone book
    printf("\nUpdated phone book:\n");
    printPhoneBook(phoneBook, 100);

    return 0;
}