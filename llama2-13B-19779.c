//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: retro
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define PHONE_BOOK_SIZE 100
#define MAX_NAME_LENGTH 20
#define MAX_PHONE_NUMBER_LENGTH 15

// Structure to store phone book entries
typedef struct {
    char name[MAX_NAME_LENGTH];
    char phone_number[MAX_PHONE_NUMBER_LENGTH];
} phone_book_entry;

// Function to initialize the phone book
void initialize_phone_book(phone_book_entry *phone_book) {
    int i;
    for (i = 0; i < PHONE_BOOK_SIZE; i++) {
        phone_book[i].name[0] = '\0';
        phone_book[i].phone_number[0] = '\0';
    }
}

// Function to add a new entry to the phone book
void add_entry_to_phone_book(phone_book_entry *phone_book, char *name, char *phone_number) {
    int i;
    for (i = 0; i < PHONE_BOOK_SIZE; i++) {
        if (strcmp(phone_book[i].name, name) == 0) {
            break;
        }
    }
    if (i == PHONE_BOOK_SIZE) {
        // Entry not found, add a new one
        printf("Adding new entry: %s %s\n", name, phone_number);
        strcpy(phone_book[i].name, name);
        strcpy(phone_book[i].phone_number, phone_number);
    }
}

// Function to search for an entry in the phone book
int search_phone_book(phone_book_entry *phone_book, char *name) {
    int i;
    for (i = 0; i < PHONE_BOOK_SIZE; i++) {
        if (strcmp(phone_book[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

// Function to print the phone book
void print_phone_book(phone_book_entry *phone_book) {
    int i;
    for (i = 0; i < PHONE_BOOK_SIZE; i++) {
        printf("%d: %s %s\n", i, phone_book[i].name, phone_book[i].phone_number);
    }
}

int main() {
    phone_book_entry phone_book[PHONE_BOOK_SIZE];
    char name[MAX_NAME_LENGTH];
    char phone_number[MAX_PHONE_NUMBER_LENGTH];

    // Initialize the phone book
    initialize_phone_book(phone_book);

    // Add some entries to the phone book
    add_entry_to_phone_book(phone_book, "John Doe", "555-1234");
    add_entry_to_phone_book(phone_book, "Jane Doe", "555-5678");
    add_entry_to_phone_book(phone_book, "Bob Smith", "555-9012");

    // Search for an entry in the phone book
    int index = search_phone_book(phone_book, "Jane Doe");
    if (index != -1) {
        printf("Found Jane Doe at index %d\n", index);
    } else {
        printf("Did not find Jane Doe\n");
    }

    // Print the phone book
    print_phone_book(phone_book);

    return 0;
}