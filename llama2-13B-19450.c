//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PHONE_BOOK_SIZE 100

// Structure to store a phone number and its owner's name
typedef struct {
    char name[50];
    char number[20];
} phone_entry;

// Function to print a menu for the phone book
void menu();

// Function to add a new phone number and its owner's name
void add_entry(phone_entry *phone_book, int size);

// Function to search for a phone number in the phone book
phone_entry *search_entry(phone_entry *phone_book, int size, char *number);

// Function to delete a phone number and its owner's name
void delete_entry(phone_entry *phone_book, int size, char *number);

int main() {
    // Initialize the phone book with 100 slots
    phone_entry phone_book[PHONE_BOOK_SIZE];

    // Print the menu
    menu();

    // Main loop to handle user input
    while (1) {
        // Print the current phone book
        printf("Current Phone Book:\n");
        for (int i = 0; i < PHONE_BOOK_SIZE; i++) {
            if (phone_book[i].name[0] != '\0') {
                printf("%d: %s %s\n", i, phone_book[i].name, phone_book[i].number);
            }
        }

        // Get user input
        printf("Enter a number to add, delete, or search: ");
        char input;
        scanf("%c", &input);

        // Handle user input
        switch (input) {
            case 'A':
                // Add a new phone number and its owner's name
                add_entry(phone_book, PHONE_BOOK_SIZE);
                break;
            case 'D':
                // Delete a phone number and its owner's name
                delete_entry(phone_book, PHONE_BOOK_SIZE, NULL);
                break;
            case 'S':
                // Search for a phone number in the phone book
                search_entry(phone_book, PHONE_BOOK_SIZE, NULL);
                break;
            default:
                printf("Invalid input. Try again.\n");
                break;
        }
    }

    return 0;
}

// Function to print a menu for the phone book
void menu() {
    printf("Phone Book Menu\n");
    printf("A - Add a new entry\n");
    printf("D - Delete an entry\n");
    printf("S - Search for an entry\n");
    printf("Q - Quit\n");
}

// Function to add a new phone number and its owner's name
void add_entry(phone_entry *phone_book, int size) {
    // Get the new phone number and owner's name from the user
    printf("Enter the new phone number: ");
    char number[20];
    scanf("%s", number);
    printf("Enter the owner's name: ");
    char name[50];
    scanf("%s", name);

    // Check if the phone number is already in the phone book
    phone_entry *found = search_entry(phone_book, size, number);
    if (found != NULL) {
        printf("Error: Phone number already in phone book!\n");
        return;
    }

    // Add the new phone number and owner's name to the phone book
    strcpy(phone_book[size].name, name);
    strcpy(phone_book[size].number, number);
    size++;

    // Check if the phone book is full
    if (size >= PHONE_BOOK_SIZE) {
        printf("Error: Phone book is full!\n");
        return;
    }
}

// Function to search for a phone number in the phone book
phone_entry *search_entry(phone_entry *phone_book, int size, char *number) {
    for (int i = 0; i < size; i++) {
        if (strcmp(phone_book[i].number, number) == 0) {
            return &phone_book[i];
        }
    }
    return NULL;
}

// Function to delete a phone number and its owner's name
void delete_entry(phone_entry *phone_book, int size, char *number) {
    for (int i = 0; i < size; i++) {
        if (strcmp(phone_book[i].number, number) == 0) {
            // Found the phone number, so delete it
            for (int j = i; j < size - 1; j++) {
                phone_book[j] = phone_book[j + 1];
            }
            size--;
            break;
        }
    }
}