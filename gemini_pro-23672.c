//GEMINI-pro DATASET v1.0 Category: Phone Book ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of entries in the phone book
#define MAX_ENTRIES 100

// Define the structure of a phone book entry
typedef struct {
    char name[50];
    char phone_number[20];
} phone_book_entry;

// Create a phone book array
phone_book_entry phone_book[MAX_ENTRIES];

// Initialize the phone book array
void initialize_phone_book() {
    for (int i = 0; i < MAX_ENTRIES; i++) {
        strcpy(phone_book[i].name, "");
        strcpy(phone_book[i].phone_number, "");
    }
}

// Add an entry to the phone book
void add_entry(char *name, char *phone_number) {
    // Find the first empty entry in the phone book
    int i = 0;
    while (i < MAX_ENTRIES && strcmp(phone_book[i].name, "") != 0) {
        i++;
    }

    // If there is an empty entry, add the new entry
    if (i < MAX_ENTRIES) {
        strcpy(phone_book[i].name, name);
        strcpy(phone_book[i].phone_number, phone_number);
    }
}

// Delete an entry from the phone book
void delete_entry(char *name) {
    // Find the entry to delete
    int i = 0;
    while (i < MAX_ENTRIES && strcmp(phone_book[i].name, name) != 0) {
        i++;
    }

    // If the entry is found, delete it
    if (i < MAX_ENTRIES) {
        strcpy(phone_book[i].name, "");
        strcpy(phone_book[i].phone_number, "");
    }
}

// Search for an entry in the phone book
char *search_entry(char *name) {
    // Find the entry to search for
    int i = 0;
    while (i < MAX_ENTRIES && strcmp(phone_book[i].name, name) != 0) {
        i++;
    }

    // If the entry is found, return the phone number
    if (i < MAX_ENTRIES) {
        return phone_book[i].phone_number;
    } else {
        return NULL;
    }
}

// Print the phone book
void print_phone_book() {
    for (int i = 0; i < MAX_ENTRIES; i++) {
        if (strcmp(phone_book[i].name, "") != 0) {
            printf("%s: %s\n", phone_book[i].name, phone_book[i].phone_number);
        }
    }
}

// Main function
int main() {
    // Initialize the phone book
    initialize_phone_book();

    // Add some entries to the phone book
    add_entry("John Smith", "555-1212");
    add_entry("Jane Doe", "555-1213");
    add_entry("Bill Jones", "555-1214");

    // Print the phone book
    print_phone_book();

    // Search for an entry in the phone book
    char *phone_number = search_entry("John Smith");
    if (phone_number != NULL) {
        printf("John Smith's phone number is %s\n", phone_number);
    } else {
        printf("John Smith not found in the phone book\n");
    }

    // Delete an entry from the phone book
    delete_entry("Jane Doe");

    // Print the phone book
    print_phone_book();

    return 0;
}