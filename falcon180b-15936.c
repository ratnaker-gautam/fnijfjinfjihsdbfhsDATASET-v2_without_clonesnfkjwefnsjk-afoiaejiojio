//Falcon-180B DATASET v1.0 Category: Phone Book ; Style: relaxed
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_NAME_LENGTH 50
#define MAX_NUMBER_LENGTH 20

// Define the structure of each contact
typedef struct {
    char name[MAX_NAME_LENGTH];
    char number[MAX_NUMBER_LENGTH];
} Contact;

// Function to add a new contact
void addContact(Contact *book[], int *numContacts) {
    printf("Enter name: ");
    scanf("%s", (*book)[*numContacts].name);
    printf("Enter number: ");
    scanf("%s", (*book)[*numContacts].number);
    (*numContacts)++;
}

// Function to display all contacts
void displayContacts(Contact book[], int numContacts) {
    printf("Name\tNumber\n");
    for (int i = 0; i < numContacts; i++) {
        printf("%s\t%s\n", book[i].name, book[i].number);
    }
}

// Function to search for a contact by name
int searchContact(Contact book[], int numContacts, char *name) {
    for (int i = 0; i < numContacts; i++) {
        if (strcmp(book[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

int main() {
    Contact book[100];
    int numContacts = 0;

    // Initialize the phone book
    for (int i = 0; i < 100; i++) {
        strcpy(book[i].name, "");
        strcpy(book[i].number, "");
    }

    // Add some contacts
    addContact(book, &numContacts);
    addContact(book, &numContacts);
    addContact(book, &numContacts);

    // Display all contacts
    printf("Phone book:\n");
    displayContacts(book, numContacts);

    // Search for a contact
    char searchName[MAX_NAME_LENGTH];
    printf("\nEnter name to search: ");
    scanf("%s", searchName);
    int index = searchContact(book, numContacts, searchName);
    if (index!= -1) {
        printf("\nFound contact:\n");
        printf("Name: %s\n", book[index].name);
        printf("Number: %s\n", book[index].number);
    } else {
        printf("\nContact not found.\n");
    }

    return 0;
}