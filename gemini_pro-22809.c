//GEMINI-pro DATASET v1.0 Category: Phone Book ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Constants
#define MAX_NAME_LENGTH 32
#define MAX_PHONE_NUMBER_LENGTH 16
#define MAX_ENTRIES 100

// Structs
typedef struct {
    char name[MAX_NAME_LENGTH];
    char phone_number[MAX_PHONE_NUMBER_LENGTH];
} phone_book_entry;

// Function prototypes
void add_entry(phone_book_entry *phone_book, int *num_entries, char *name, char *phone_number);
void remove_entry(phone_book_entry *phone_book, int *num_entries, char *name);
void find_entry(phone_book_entry *phone_book, int num_entries, char *name);
void print_phone_book(phone_book_entry *phone_book, int num_entries);

// Main function
int main() {
    // Create the phone book
    phone_book_entry phone_book[MAX_ENTRIES];

    // Initialize the number of entries
    int num_entries = 0;

    // Add some entries to the phone book
    add_entry(phone_book, &num_entries, "John Smith", "555-1234");
    add_entry(phone_book, &num_entries, "Jane Doe", "555-5678");
    add_entry(phone_book, &num_entries, "John Doe", "555-9012");

    // Print the phone book
    print_phone_book(phone_book, num_entries);

    // Find an entry in the phone book
    find_entry(phone_book, num_entries, "John Doe");

    // Remove an entry from the phone book
    remove_entry(phone_book, &num_entries, "John Smith");

    // Print the phone book again
    print_phone_book(phone_book, num_entries);

    return 0;
}

// Add an entry to the phone book
void add_entry(phone_book_entry *phone_book, int *num_entries, char *name, char *phone_number) {
    // Check if the phone book is full
    if (*num_entries >= MAX_ENTRIES) {
        printf("Error: The phone book is full.\n");
        return;
    }

    // Check if the name is valid
    if (strlen(name) == 0) {
        printf("Error: The name is invalid.\n");
        return;
    }

    // Check if the phone number is valid
    if (strlen(phone_number) == 0) {
        printf("Error: The phone number is invalid.\n");
        return;
    }

    // Add the entry to the phone book
    strcpy(phone_book[*num_entries].name, name);
    strcpy(phone_book[*num_entries].phone_number, phone_number);

    // Increment the number of entries
    (*num_entries)++;
}

// Remove an entry from the phone book
void remove_entry(phone_book_entry *phone_book, int *num_entries, char *name) {
    // Check if the name is valid
    if (strlen(name) == 0) {
        printf("Error: The name is invalid.\n");
        return;
    }

    // Find the entry in the phone book
    int index = -1;
    for (int i = 0; i < *num_entries; i++) {
        if (strcmp(phone_book[i].name, name) == 0) {
            index = i;
            break;
        }
    }

    // Check if the entry was found
    if (index == -1) {
        printf("Error: The entry was not found.\n");
        return;
    }

    // Remove the entry from the phone book
    for (int i = index; i < *num_entries - 1; i++) {
        phone_book[i] = phone_book[i + 1];
    }

    // Decrement the number of entries
    (*num_entries)--;
}

// Find an entry in the phone book
void find_entry(phone_book_entry *phone_book, int num_entries, char *name) {
    // Check if the name is valid
    if (strlen(name) == 0) {
        printf("Error: The name is invalid.\n");
        return;
    }

    // Find the entry in the phone book
    int index = -1;
    for (int i = 0; i < num_entries; i++) {
        if (strcmp(phone_book[i].name, name) == 0) {
            index = i;
            break;
        }
    }

    // Check if the entry was found
    if (index == -1) {
        printf("Error: The entry was not found.\n");
        return;
    }

    // Print the entry
    printf("%s: %s\n", phone_book[index].name, phone_book[index].phone_number);
}

// Print the phone book
void print_phone_book(phone_book_entry *phone_book, int num_entries) {
    printf("Phone Book:\n");

    for (int i = 0; i < num_entries; i++) {
        printf("%s: %s\n", phone_book[i].name, phone_book[i].phone_number);
    }
}