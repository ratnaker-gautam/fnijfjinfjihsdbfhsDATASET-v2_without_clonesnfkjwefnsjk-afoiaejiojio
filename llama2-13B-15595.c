//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

// Define the structure to store phone book entries
typedef struct {
    char name[50];  // Name of the person
    char number[20]; // Phone number of the person
    bool is_primary; // Whether the number is primary or not
} phone_entry;

// Define an array to store all phone book entries
phone_entry phone_book[100];

// Function to add a new entry to the phone book
void add_entry(char *name, char *number) {
    int i; // Loop counter

    // Check if the name already exists in the phone book
    for (i = 0; i < 100; i++) {
        if (strcmp(phone_book[i].name, name) == 0) {
            // Name already exists, so update the number
            strcpy(phone_book[i].number, number);
            return;
        }
    }

    // Name does not exist, so add a new entry
    strcpy(phone_book[i].name, name);
    strcpy(phone_book[i].number, number);
    phone_book[i].is_primary = false;
    i++;
}

// Function to search for a specific entry in the phone book
phone_entry *search_entry(char *name) {
    int i; // Loop counter

    for (i = 0; i < 100; i++) {
        if (strcmp(phone_book[i].name, name) == 0) {
            return &phone_book[i];
        }
    }

    return NULL;
}

// Function to set a primary number for a specific entry
void set_primary(char *name, char *number) {
    phone_entry *entry = search_entry(name);

    if (entry != NULL) {
        entry->is_primary = true;
        strcpy(entry->number, number);
    }
}

// Function to display all entries in the phone book
void display_entries() {
    int i; // Loop counter

    for (i = 0; i < 100; i++) {
        if (phone_book[i].is_primary) {
            printf("%s (primary): %s\n", phone_book[i].name, phone_book[i].number);
        } else {
            printf("%s: %s\n", phone_book[i].name, phone_book[i].number);
        }
    }
}

int main() {
    // Add some entries to the phone book
    add_entry("John Doe", "555-1234");
    add_entry("Jane Doe", "555-5678");
    add_entry("Bob Smith", "555-9012");

    // Set a primary number for John Doe
    set_primary("John Doe", "555-2345");

    // Display all entries in the phone book
    display_entries();

    return 0;
}