//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PHONE_BOOK_SIZE 100

// Structure to hold a phone book entry
struct phone_book_entry {
    char name[50];
    char number[20];
};

// Function to initialize the phone book
void init_phone_book(struct phone_book_entry *phone_book) {
    int i;
    for (i = 0; i < PHONE_BOOK_SIZE; i++) {
        phone_book[i].name[0] = '\0';
        phone_book[i].number[0] = '\0';
    }
}

// Function to add a new entry to the phone book
void add_entry(struct phone_book_entry *phone_book, char *name, char *number) {
    int i;
    for (i = 0; i < PHONE_BOOK_SIZE; i++) {
        if (strcmp(phone_book[i].name, name) == 0) {
            // Entry already exists, update the number
            strcpy(phone_book[i].number, number);
            return;
        }
    }
    // Entry does not exist, add it to the end of the list
    strcpy(phone_book[i].name, name);
    strcpy(phone_book[i].number, number);
    i++;
}

// Function to search the phone book for a specific name
struct phone_book_entry *search_phone_book(struct phone_book_entry *phone_book, char *name) {
    int i;
    for (i = 0; i < PHONE_BOOK_SIZE; i++) {
        if (strcmp(phone_book[i].name, name) == 0) {
            return &phone_book[i];
        }
    }
    return NULL;
}

// Function to print the phone book
void print_phone_book(struct phone_book_entry *phone_book) {
    int i;
    for (i = 0; i < PHONE_BOOK_SIZE; i++) {
        printf("%s: %s\n", phone_book[i].name, phone_book[i].number);
    }
}

int main() {
    struct phone_book_entry phone_book[PHONE_BOOK_SIZE];
    init_phone_book(phone_book);

    // Add some entries to the phone book
    add_entry(phone_book, "John Doe", "555-1234");
    add_entry(phone_book, "Jane Doe", "555-5678");
    add_entry(phone_book, "Bob Smith", "555-9012");

    // Search the phone book for a specific name
    struct phone_book_entry *entry = search_phone_book(phone_book, "Jane Doe");
    if (entry != NULL) {
        printf("Jane Doe's number is: %s\n", entry->number);
    } else {
        printf("Jane Doe is not in the phone book.\n");
    }

    // Print the entire phone book
    print_phone_book(phone_book);

    return 0;
}