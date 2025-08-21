//Code Llama-13B DATASET v1.0 Category: Phone Book ; Style: Cyberpunk
// Cyberpunk Phone Book Program

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Structure to store contact information
struct Contact {
    char name[50];
    char number[20];
};

// Function to add a contact to the phone book
void addContact(struct Contact *phoneBook, int *count, char *name, char *number) {
    strcpy(phoneBook[*count].name, name);
    strcpy(phoneBook[*count].number, number);
    *count += 1;
}

// Function to search for a contact in the phone book
int searchContact(struct Contact *phoneBook, int count, char *name) {
    for (int i = 0; i < count; i++) {
        if (strcmp(phoneBook[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

// Function to delete a contact from the phone book
void deleteContact(struct Contact *phoneBook, int *count, int index) {
    for (int i = index; i < *count - 1; i++) {
        phoneBook[i] = phoneBook[i + 1];
    }
    *count -= 1;
}

// Function to display the phone book
void displayPhoneBook(struct Contact *phoneBook, int count) {
    for (int i = 0; i < count; i++) {
        printf("%s - %s\n", phoneBook[i].name, phoneBook[i].number);
    }
}

int main() {
    // Create an array of contacts
    struct Contact phoneBook[100];
    int count = 0;

    // Add some contacts
    addContact(phoneBook, &count, "John", "555-1234");
    addContact(phoneBook, &count, "Jane", "555-5678");
    addContact(phoneBook, &count, "Bob", "555-9012");

    // Search for a contact
    int index = searchContact(phoneBook, count, "Jane");
    if (index != -1) {
        printf("Contact found at index %d\n", index);
    } else {
        printf("Contact not found\n");
    }

    // Delete a contact
    deleteContact(phoneBook, &count, index);

    // Display the phone book
    displayPhoneBook(phoneBook, count);

    return 0;
}