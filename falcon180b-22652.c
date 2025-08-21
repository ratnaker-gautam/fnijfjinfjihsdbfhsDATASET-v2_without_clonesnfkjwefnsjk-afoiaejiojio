//Falcon-180B DATASET v1.0 Category: Phone Book ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define structure for contact information
typedef struct {
    char name[50];
    char phone[15];
} contact;

// Function to add new contact
void add_contact(contact phonebook[], int size, int *count, char name[], char phone[]) {
    if (*count == size) {
        printf("\nPhone book is full. Cannot add more contacts.\n");
        return;
    }
    strcpy(phonebook[*count].name, name);
    strcpy(phonebook[*count].phone, phone);
    (*count)++;
}

// Function to search for contact by name
int search_contact(contact phonebook[], int size, char name[]) {
    int i;
    for (i = 0; i < size; i++) {
        if (strcmp(phonebook[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

// Function to display contact information
void display_contact(contact phonebook[], int size, int index) {
    if (index == -1) {
        printf("\nContact not found.\n");
        return;
    }
    printf("\nName: %s\nPhone: %s\n", phonebook[index].name, phonebook[index].phone);
}

// Function to delete contact by name
void delete_contact(contact phonebook[], int size, int *count, char name[]) {
    int index = search_contact(phonebook, size, name);
    if (index == -1) {
        printf("\nContact not found.\n");
        return;
    }
    memmove(phonebook + index, phonebook + index + 1, (*count - index - 1) * sizeof(contact));
    (*count)--;
}

int main() {
    int size = 10;
    int count = 0;
    contact phonebook[size];

    // Initialize phone book with sample contacts
    add_contact(phonebook, size, &count, "John Doe", "123-456-7890");
    add_contact(phonebook, size, &count, "Jane Smith", "987-654-3210");

    // Example usage of functions
    display_contact(phonebook, size, 0);
    delete_contact(phonebook, size, &count, "John Doe");
    add_contact(phonebook, size, &count, "Bob Johnson", "555-555-5555");
    search_contact(phonebook, size, "Jane Smith");

    return 0;
}