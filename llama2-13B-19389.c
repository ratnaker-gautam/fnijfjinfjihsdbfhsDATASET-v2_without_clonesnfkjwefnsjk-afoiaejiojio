//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PHONE_BOOK_SIZE 100
#define MAX_NAME_LENGTH 25
#define MAX_PHONE_NUMBER_LENGTH 15

// Declare a struct to store the phone book entries
struct phone_book_entry {
    char name[MAX_NAME_LENGTH];
    char phone_number[MAX_PHONE_NUMBER_LENGTH];
};

// Declare an array to store the phone book entries
struct phone_book_entry phone_book[PHONE_BOOK_SIZE];

// Function to print the phone book entries
void print_phone_book() {
    int i;
    for (i = 0; i < PHONE_BOOK_SIZE; i++) {
        printf("%d. %s\n", i + 1, phone_book[i].name);
    }
}

// Function to add a new entry to the phone book
void add_entry(char *name, char *phone_number) {
    int i;
    for (i = 0; i < PHONE_BOOK_SIZE; i++) {
        if (strcmp(phone_book[i].name, name) != 0) {
            break;
        }
    }
    if (i == PHONE_BOOK_SIZE) {
        printf("Phone book is full. Sorry, cannot add more entries.\n");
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
        printf("Entry not found. Sorry, cannot delete.\n");
        return;
    }
    memset(phone_book[i].name, 0, MAX_NAME_LENGTH);
    memset(phone_book[i].phone_number, 0, MAX_PHONE_NUMBER_LENGTH);
}

int main() {
    // Add some entries to the phone book
    add_entry("John Doe", "555-1234");
    add_entry("Jane Doe", "555-5678");
    add_entry("Bob Smith", "555-9012");

    // Search for an entry
    struct phone_book_entry *entry = search_entry("John Doe");
    if (entry != NULL) {
        printf("Found entry: %s %s\n", entry->name, entry->phone_number);
    } else {
        printf("Entry not found. Sorry.\n");
    }

    // Delete an entry
    delete_entry("Jane Doe");

    // Print the phone book entries
    print_phone_book();

    return 0;
}