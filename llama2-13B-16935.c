//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the phone book structure
typedef struct {
    char name[50]; // Name of the person
    char number[20]; // Phone number of the person
} phone_book;

// Define an array to store the phone book entries
phone_book phone_book_array[10];

// Function to add an entry to the phone book
void add_entry(char *name, char *number) {
    int i; // Loop counter

    // Find an empty slot in the array
    for (i = 0; i < 10; i++) {
        if (phone_book_array[i].name[0] == '\0') {
            break;
        }
    }

    // If no empty slot found, overflow!
    if (i == 10) {
        printf("Oops! The phone book is full! :O\n");
        return;
    }

    // Copy the name and number to the array
    strcpy(phone_book_array[i].name, name);
    strcpy(phone_book_array[i].number, number);

    // Print a success message
    printf("Entry added successfully! 🎉\n");
}

// Function to search the phone book
phone_book* search(char *name) {
    int i; // Loop counter

    // Loop through the array
    for (i = 0; i < 10; i++) {
        if (strcmp(name, phone_book_array[i].name) == 0) {
            return &phone_book_array[i];
        }
    }

    // If not found, print a failure message
    printf("Sorry, %s not found in the phone book. 😔\n", name);
    return NULL;
}

int main() {
    // Test the add_entry function
    add_entry("Alice", "1234567890");
    add_entry("Bob", "9876543210");
    add_entry("Charlie", "5678901234");

    // Test the search function
    phone_book* alice = search("Alice");
    if (alice != NULL) {
        printf("Alice's number is: %s\n", alice->number);
    } else {
        printf("Sorry, Alice not found in the phone book. 😔\n");
    }

    return 0;
}