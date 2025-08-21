//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define PHONE_BOOK_SIZE 100
#define NAME_LENGTH 20
#define PHONE_NUMBER_LENGTH 15

// Structure to store phone book entry
typedef struct {
    char name[NAME_LENGTH];
    char phone_number[PHONE_NUMBER_LENGTH];
} phone_book_entry;

// Function to initialize phone book
void initialize_phone_book(phone_book_entry *phone_book, int size) {
    int i;
    for (i = 0; i < size; i++) {
        phone_book[i].name[0] = '\0';
        phone_book[i].phone_number[0] = '\0';
    }
}

// Function to add a new entry to the phone book
void add_entry_to_phone_book(phone_book_entry *phone_book, char *name, char *phone_number) {
    int i;
    for (i = 0; i < PHONE_BOOK_SIZE; i++) {
        if (strcmp(phone_book[i].name, name) == 0) {
            // Entry already exists, update the phone number
            strcpy(phone_book[i].phone_number, phone_number);
            return;
        }
    }
    // Entry does not exist, add it to the end of the list
    strcpy(phone_book[i].name, name);
    strcpy(phone_book[i].phone_number, phone_number);
    i++;
}

// Function to search for a specific entry in the phone book
phone_book_entry *search_phone_book(phone_book_entry *phone_book, char *name) {
    int i;
    for (i = 0; i < PHONE_BOOK_SIZE; i++) {
        if (strcmp(phone_book[i].name, name) == 0) {
            return &phone_book[i];
        }
    }
    return NULL;
}

// Function to print the phone book
void print_phone_book(phone_book_entry *phone_book) {
    int i;
    for (i = 0; i < PHONE_BOOK_SIZE; i++) {
        printf("%s %s\n", phone_book[i].name, phone_book[i].phone_number);
    }
}

int main() {
    phone_book_entry phone_book[PHONE_BOOK_SIZE];
    char name[NAME_LENGTH];
    char phone_number[PHONE_NUMBER_LENGTH];
    int i;

    // Initialize the phone book
    initialize_phone_book(phone_book, PHONE_BOOK_SIZE);

    // Add some entries to the phone book
    add_entry_to_phone_book(phone_book, "John Doe", "555-1234");
    add_entry_to_phone_book(phone_book, "Jane Doe", "555-5678");
    add_entry_to_phone_book(phone_book, "Bob Smith", "555-9012");

    // Search for an entry in the phone book
    phone_book_entry *entry = search_phone_book(phone_book, "Jane Doe");
    if (entry != NULL) {
        printf("Found Jane Doe with phone number 555-5678\n");
    } else {
        printf("No entry found for Jane Doe\n");
    }

    // Print the phone book
    print_phone_book(phone_book);

    return 0;
}