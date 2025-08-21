//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: scientific
// Phone book example program with a scientific twist

// Include necessary headers
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define constants and variables
#define MAX_NAME_LENGTH 256
#define MAX_PHONE_NUMBER_LENGTH 16
#define PHONE_BOOK_SIZE 100

// Structure to store phone book entries
struct phone_book_entry {
    char name[MAX_NAME_LENGTH];
    char phone_number[MAX_PHONE_NUMBER_LENGTH];
};

// Array to store phone book entries
struct phone_book_entry phone_book[PHONE_BOOK_SIZE];

// Function to insert a new entry into the phone book
void insert_entry(char *name, char *phone_number) {
    int i;
    for (i = 0; i < PHONE_BOOK_SIZE; i++) {
        if (strcmp(phone_book[i].name, name) != 0) {
            break;
        }
    }
    if (i == PHONE_BOOK_SIZE) {
        printf("Phone book is full. Please delete some entries before inserting new ones.\n");
        return;
    }
    strcpy(phone_book[i].name, name);
    strcpy(phone_book[i].phone_number, phone_number);
}

// Function to search for an entry in the phone book
struct phone_book_entry *search_entry(char *name) {
    int i;
    for (i = 0; i < PHONE_BOOK_SIZE; i++) {
        if (strcmp(phone_book[i].name, name) == 0) {
            return &phone_book[i];
        }
    }
    return NULL;
}

// Function to delete an entry from the phone book
void delete_entry(char *name) {
    int i;
    for (i = 0; i < PHONE_BOOK_SIZE; i++) {
        if (strcmp(phone_book[i].name, name) == 0) {
            break;
        }
    }
    if (i == PHONE_BOOK_SIZE) {
        printf("Entry not found in phone book.\n");
        return;
    }
    memset(&phone_book[i], 0, sizeof(struct phone_book_entry));
}

// Main function
int main() {
    // Insert some entries into the phone book
    insert_entry("John Doe", "555-1234");
    insert_entry("Jane Doe", "555-5678");
    insert_entry("Bob Smith", "555-9012");

    // Search for an entry in the phone book
    struct phone_book_entry *entry = search_entry("John Doe");
    if (entry != NULL) {
        printf("John Doe's phone number is %s.\n", entry->phone_number);
    } else {
        printf("Entry not found in phone book.\n");
    }

    // Delete an entry from the phone book
    delete_entry("Jane Doe");

    return 0;
}