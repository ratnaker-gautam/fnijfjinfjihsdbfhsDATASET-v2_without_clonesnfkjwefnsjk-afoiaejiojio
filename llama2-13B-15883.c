//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define PHONE_BOOK_SIZE 100
#define PHONE_NUMBER_LENGTH 10

// Structure to store phone book entries
struct phone_book_entry {
    char name[20];
    char phone_number[PHONE_NUMBER_LENGTH];
};

// Function to print the phone book
void print_phone_book(struct phone_book_entry phone_book[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d) %s %s\n", i + 1, phone_book[i].name, phone_book[i].phone_number);
    }
}

// Function to add a new entry to the phone book
void add_entry(struct phone_book_entry phone_book[], char name[], char phone_number[]) {
    int i;
    for (i = 0; i < PHONE_BOOK_SIZE; i++) {
        if (strcmp(phone_book[i].name, name) != 0) {
            break;
        }
    }
    if (i == PHONE_BOOK_SIZE) {
        printf("Phone book full, cannot add new entry\n");
        return;
    }
    strcpy(phone_book[i].name, name);
    strcpy(phone_book[i].phone_number, phone_number);
}

// Function to search the phone book for a specific name
struct phone_book_entry* search_phone_book(struct phone_book_entry phone_book[], int size, char name[]) {
    int i;
    for (i = 0; i < size; i++) {
        if (strcmp(phone_book[i].name, name) == 0) {
            return &phone_book[i];
        }
    }
    return NULL;
}

int main() {
    // Create a phone book with 100 entries
    struct phone_book_entry phone_book[PHONE_BOOK_SIZE];
    for (int i = 0; i < PHONE_BOOK_SIZE; i++) {
        phone_book[i].name[0] = '\0';
        phone_book[i].phone_number[0] = '\0';
    }

    // Add some entries to the phone book
    add_entry(phone_book, "John Doe", "555-1234");
    add_entry(phone_book, "Jane Doe", "555-5678");
    add_entry(phone_book, "Bob Smith", "555-9012");

    // Search the phone book for a specific name
    struct phone_book_entry* entry = search_phone_book(phone_book, PHONE_BOOK_SIZE, "Jane Doe");
    if (entry != NULL) {
        printf("Found entry for Jane Doe: %s %s\n", entry->name, entry->phone_number);
    } else {
        printf("No entry found for Jane Doe\n");
    }

    // Print the phone book
    print_phone_book(phone_book, PHONE_BOOK_SIZE);

    return 0;
}