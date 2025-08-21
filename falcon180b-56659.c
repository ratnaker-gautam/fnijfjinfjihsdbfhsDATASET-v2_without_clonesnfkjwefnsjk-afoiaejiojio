//Falcon-180B DATASET v1.0 Category: Phone Book ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Struct for a contact
typedef struct contact {
    char name[50];
    char number[15];
} Contact;

// Function to add a contact
void addContact(Contact* contacts, int size, int* count, char* name, char* number) {
    if (*count >= size) {
        printf("Sorry, phone book is full.\n");
        return;
    }

    strcpy(contacts[*count].name, name);
    strcpy(contacts[*count].number, number);

    (*count)++;
}

// Function to search for a contact by name
int searchContactByName(Contact* contacts, int size, char* name) {
    for (int i = 0; i < size; i++) {
        if (strcmp(contacts[i].name, name) == 0) {
            return i;
        }
    }

    return -1; // Contact not found
}

// Function to search for a contact by number
int searchContactByNumber(Contact* contacts, int size, char* number) {
    for (int i = 0; i < size; i++) {
        if (strcmp(contacts[i].number, number) == 0) {
            return i;
        }
    }

    return -1; // Contact not found
}

// Function to print all contacts
void printContacts(Contact* contacts, int size, int count) {
    printf("Phone Book:\n");
    for (int i = 0; i < count; i++) {
        printf("%s - %s\n", contacts[i].name, contacts[i].number);
    }
}

int main() {
    Contact contacts[100];
    int count = 0;

    // Add some contacts
    addContact(contacts, 100, &count, "John Doe", "555-1234");
    addContact(contacts, 100, &count, "Jane Smith", "555-5678");

    // Print all contacts
    printContacts(contacts, 100, count);

    // Search for a contact by name
    int index = searchContactByName(contacts, 100, "Jane Smith");
    if (index!= -1) {
        printf("Found contact: %s - %s\n", contacts[index].name, contacts[index].number);
    } else {
        printf("Contact not found.\n");
    }

    // Search for a contact by number
    index = searchContactByNumber(contacts, 100, "555-5678");
    if (index!= -1) {
        printf("Found contact: %s - %s\n", contacts[index].name, contacts[index].number);
    } else {
        printf("Contact not found.\n");
    }

    return 0;
}