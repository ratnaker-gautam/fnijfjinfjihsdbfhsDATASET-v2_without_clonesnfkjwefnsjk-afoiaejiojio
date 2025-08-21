//GEMINI-pro DATASET v1.0 Category: Phone Book ; Style: statistical
#include <stdio.h>
#include <stdlib.h>

// Define the maximum number of entries in the phone book
#define MAX_ENTRIES 100

// Define the structure of a phone book entry
typedef struct phone_book_entry {
    char name[32];
    char phone_number[16];
} phone_book_entry;

// Declare the phone book array
phone_book_entry phone_book[MAX_ENTRIES];

// Define the number of entries in the phone book
int num_entries = 0;

// Function to add an entry to the phone book
void add_entry(char *name, char *phone_number) {
    // Check if the phone book is full
    if (num_entries == MAX_ENTRIES) {
        printf("The phone book is full. Cannot add new entry.\n");
        return;
    }

    // Copy the name and phone number to the new entry
    strcpy(phone_book[num_entries].name, name);
    strcpy(phone_book[num_entries].phone_number, phone_number);

    // Increment the number of entries in the phone book
    num_entries++;
}

// Function to search for an entry in the phone book
int search_entry(char *name) {
    // Loop through the phone book entries
    for (int i = 0; i < num_entries; i++) {
        // Check if the name matches the search term
        if (strcmp(phone_book[i].name, name) == 0) {
            // Return the index of the matching entry
            return i;
        }
    }

    // Return -1 if the name was not found
    return -1;
}

// Function to print the phone book
void print_phone_book() {
    // Loop through the phone book entries
    for (int i = 0; i < num_entries; i++) {
        // Print the name and phone number of each entry
        printf("%s: %s\n", phone_book[i].name, phone_book[i].phone_number);
    }
}

// Function to generate random phone book data
void generate_random_data() {
    // Define an array of random names
    char *names[] = {"Alice", "Bob", "Carol", "Dave", "Eve", "Frank", "George", "Helen", "Ian", "Jack"};

    // Define an array of random phone numbers
    char *phone_numbers[] = {"555-1212", "555-1213", "555-1214", "555-1215", "555-1216", "555-1217", "555-1218", "555-1219", "555-1220", "555-1221"};

    // Add 100 random entries to the phone book
    for (int i = 0; i < 100; i++) {
        add_entry(names[rand() % 10], phone_numbers[rand() % 10]);
    }
}

// Main function
int main() {
    // Generate random phone book data
    generate_random_data();

    // Print the phone book
    print_phone_book();

    // Search for an entry in the phone book
    int index = search_entry("Alice");
    if (index != -1) {
        printf("Found Alice at index %d\n", index);
    } else {
        printf("Alice not found in the phone book\n");
    }

    return 0;
}