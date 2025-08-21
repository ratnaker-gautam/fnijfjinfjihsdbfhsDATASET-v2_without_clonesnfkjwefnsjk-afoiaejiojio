//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <assert.h>

#define PHONE_BOOK_SIZE 100
#define MAX_NAME_LENGTH 256
#define MAX_PHONE_NUMBER_LENGTH 20

// Structure to store a phone book entry
struct phone_book_entry {
    char name[MAX_NAME_LENGTH];
    char phone_number[MAX_PHONE_NUMBER_LENGTH];
};

// Function to initialize the phone book
void init_phone_book(struct phone_book_entry phone_book[PHONE_BOOK_SIZE]) {
    int i;
    for (i = 0; i < PHONE_BOOK_SIZE; i++) {
        phone_book[i].name[0] = '\0';
        phone_book[i].phone_number[0] = '\0';
    }
}

// Function to add a new entry to the phone book
void add_entry(struct phone_book_entry phone_book[PHONE_BOOK_SIZE], char name[MAX_NAME_LENGTH], char phone_number[MAX_PHONE_NUMBER_LENGTH]) {
    int i;
    for (i = 0; i < PHONE_BOOK_SIZE; i++) {
        if (strcmp(phone_book[i].name, name) == 0) {
            // Entry already exists, update the phone number
            strcpy(phone_book[i].phone_number, phone_number);
            return;
        }
    }
    // Entry does not exist, add a new one
    strcpy(phone_book[i].name, name);
    strcpy(phone_book[i].phone_number, phone_number);
    i++;
}

// Function to search for an entry in the phone book
struct phone_book_entry search_entry(struct phone_book_entry phone_book[PHONE_BOOK_SIZE], char name[]) {
    int i;
    for (i = 0; i < PHONE_BOOK_SIZE; i++) {
        if (strcmp(phone_book[i].name, name) == 0) {
            return phone_book[i];
        }
    }
    return (struct phone_book_entry){0, 0};
}

// Function to delete an entry from the phone book
void delete_entry(struct phone_book_entry phone_book[PHONE_BOOK_SIZE], char name[]) {
    int i;
    for (i = 0; i < PHONE_BOOK_SIZE; i++) {
        if (strcmp(phone_book[i].name, name) == 0) {
            // Found the entry, delete it
            memset(phone_book[i].name, 0, MAX_NAME_LENGTH);
            memset(phone_book[i].phone_number, 0, MAX_PHONE_NUMBER_LENGTH);
            return;
        }
    }
}

int main() {
    struct phone_book_entry phone_book[PHONE_BOOK_SIZE];
    init_phone_book(phone_book);

    // Add some entries to the phone book
    add_entry(phone_book, "John Doe", "555-1234");
    add_entry(phone_book, "Jane Doe", "555-5678");
    add_entry(phone_book, "Bob Smith", "555-9012");

    // Search for an entry in the phone book
    struct phone_book_entry found_entry = search_entry(phone_book, "John Doe");
    if (found_entry.name != NULL) {
        printf("Found entry for John Doe with phone number %s\n", found_entry.phone_number);
    } else {
        printf("No entry found for John Doe\n");
    }

    // Delete an entry from the phone book
    delete_entry(phone_book, "Jane Doe");

    return 0;
}