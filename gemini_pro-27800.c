//GEMINI-pro DATASET v1.0 Category: Phone Book ; Style: Linus Torvalds
// Linus Torvalds-style Phone Book Example Program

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

// Declare the phone book array
phone_book_entry phone_book[MAX_ENTRIES];

// Declare the current number of entries in the phone book
int num_entries = 0;

// Function to add a new entry to the phone book
void add_entry(char *name, char *phone_number) {
    // Check if the phone book is full
    if (num_entries >= MAX_ENTRIES) {
        printf("Error: Phone book is full.\n");
        return;
    }

    // Copy the name and phone number into the new entry
    strcpy(phone_book[num_entries].name, name);
    strcpy(phone_book[num_entries].phone_number, phone_number);

    // Increment the number of entries
    num_entries++;
}

// Function to find an entry in the phone book by name
phone_book_entry *find_entry(char *name) {
    // Iterate over the phone book entries
    for (int i = 0; i < num_entries; i++) {
        // Check if the name matches
        if (strcmp(phone_book[i].name, name) == 0) {
            // Return the entry
            return &phone_book[i];
        }
    }

    // Return NULL if the entry was not found
    return NULL;
}

// Function to delete an entry from the phone book by name
void delete_entry(char *name) {
    // Find the entry
    phone_book_entry *entry = find_entry(name);

    // Check if the entry was found
    if (entry == NULL) {
        printf("Error: Entry not found.\n");
        return;
    }

    // Shift the entries after the deleted entry to the left
    for (int i = entry - phone_book; i < num_entries - 1; i++) {
        phone_book[i] = phone_book[i + 1];
    }

    // Decrement the number of entries
    num_entries--;
}

// Function to print the phone book
void print_phone_book() {
    // Iterate over the phone book entries
    for (int i = 0; i < num_entries; i++) {
        // Print the entry
        printf("%s: %s\n", phone_book[i].name, phone_book[i].phone_number);
    }
}

// Main function
int main() {
    // Add some entries to the phone book
    add_entry("Linus Torvalds", "+1 555-1234567");
    add_entry("Alan Cox", "+1 555-2345678");
    add_entry("Andrew Morton", "+1 555-3456789");

    // Print the phone book
    print_phone_book();

    // Find an entry in the phone book
    phone_book_entry *entry = find_entry("Linus Torvalds");

    // Check if the entry was found
    if (entry != NULL) {
        // Print the entry
        printf("Found entry: %s: %s\n", entry->name, entry->phone_number);
    }
    else {
        printf("Entry not found.\n");
    }

    // Delete an entry from the phone book
    delete_entry("Andrew Morton");

    // Print the phone book
    print_phone_book();

    return 0;
}