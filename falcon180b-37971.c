//Falcon-180B DATASET v1.0 Category: Phone Book ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of entries in the phone book
#define MAX_ENTRIES 1000

// Define the structure of each entry in the phone book
typedef struct {
    char name[30];
    char phone[20];
} entry_t;

// Declare the phone book array
entry_t phone_book[MAX_ENTRIES];

// Declare the number of entries in the phone book
int num_entries = 0;

// Function to add a new entry to the phone book
void add_entry(char *name, char *phone) {
    // Check if the phone book is full
    if (num_entries >= MAX_ENTRIES) {
        printf("Error: Phone book is full.\n");
        return;
    }

    // Add the new entry to the phone book
    strcpy(phone_book[num_entries].name, name);
    strcpy(phone_book[num_entries].phone, phone);

    // Increment the number of entries in the phone book
    num_entries++;
}

// Function to search for an entry in the phone book
int search_entry(char *name) {
    // Search for the entry in the phone book
    for (int i = 0; i < num_entries; i++) {
        if (strcmp(phone_book[i].name, name) == 0) {
            // Entry found, return its index
            return i;
        }
    }

    // Entry not found, return -1
    return -1;
}

// Function to display all entries in the phone book
void display_entries() {
    // Display the header
    printf("Name\tPhone\n");

    // Display each entry in the phone book
    for (int i = 0; i < num_entries; i++) {
        printf("%s\t%s\n", phone_book[i].name, phone_book[i].phone);
    }
}

// Main function
int main() {
    // Add some sample entries to the phone book
    add_entry("John Doe", "555-1234");
    add_entry("Jane Doe", "555-5678");
    add_entry("Bob Smith", "555-9012");

    // Display all entries in the phone book
    display_entries();

    // Search for an entry in the phone book
    int index = search_entry("Jane Doe");
    if (index!= -1) {
        printf("Found entry for %s at index %d.\n", "Jane Doe", index);
    } else {
        printf("Entry not found.\n");
    }

    // Add some more entries to the phone book
    add_entry("Alice Johnson", "555-3456");
    add_entry("Charlie Brown", "555-7890");

    // Display all entries in the phone book
    display_entries();

    return 0;
}