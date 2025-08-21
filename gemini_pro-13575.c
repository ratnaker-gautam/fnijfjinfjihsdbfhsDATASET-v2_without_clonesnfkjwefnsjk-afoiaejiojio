//GEMINI-pro DATASET v1.0 Category: Phone Book ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of phone book entries
#define MAX_ENTRIES 100

// Define the structure of a phone book entry
typedef struct {
    char name[50];
    char number[20];
} phone_entry;

// Create a phone book array
phone_entry phone_book[MAX_ENTRIES];

// Function to add a new entry to the phone book
void add_entry(char *name, char *number) {
    // Find the first empty entry in the phone book
    int i;
    for (i = 0; i < MAX_ENTRIES; i++) {
        if (phone_book[i].name[0] == '\0') {
            break;
        }
    }

    // If there are no empty entries, print an error message
    if (i == MAX_ENTRIES) {
        printf("Phone book is full!\n");
        return;
    }

    // Copy the name and number into the phone book entry
    strcpy(phone_book[i].name, name);
    strcpy(phone_book[i].number, number);

    // Print a success message
    printf("Entry added successfully!\n");
}

// Function to search for an entry in the phone book
void search_entry(char *name) {
    // Find the entry in the phone book
    int i;
    for (i = 0; i < MAX_ENTRIES; i++) {
        if (strcmp(phone_book[i].name, name) == 0) {
            break;
        }
    }

    // If the entry is found, print the number
    if (i < MAX_ENTRIES) {
        printf("Number: %s\n", phone_book[i].number);
    } else {
        printf("Entry not found!\n");
    }
}

// Function to delete an entry from the phone book
void delete_entry(char *name) {
    // Find the entry in the phone book
    int i;
    for (i = 0; i < MAX_ENTRIES; i++) {
        if (strcmp(phone_book[i].name, name) == 0) {
            break;
        }
    }

    // If the entry is found, delete it
    if (i < MAX_ENTRIES) {
        phone_book[i].name[0] = '\0';
        phone_book[i].number[0] = '\0';
        printf("Entry deleted successfully!\n");
    } else {
        printf("Entry not found!\n");
    }
}

// Function to print the phone book
void print_phone_book() {
    // Print the phone book entries
    int i;
    for (i = 0; i < MAX_ENTRIES; i++) {
        if (phone_book[i].name[0] != '\0') {
            printf("%s: %s\n", phone_book[i].name, phone_book[i].number);
        }
    }
}

// Main function
int main() {
    // Add some entries to the phone book
    add_entry("John Doe", "555-1212");
    add_entry("Jane Doe", "555-1213");
    add_entry("Bob Smith", "555-1214");

    // Search for an entry in the phone book
    search_entry("John Doe");

    // Delete an entry from the phone book
    delete_entry("Jane Doe");

    // Print the phone book
    print_phone_book();

    return 0;
}