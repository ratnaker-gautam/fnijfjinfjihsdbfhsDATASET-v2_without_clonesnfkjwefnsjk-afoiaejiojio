//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define PHONE_BOOK_SIZE 1000
#define PHONE_NUMBER_LENGTH 10

// Structure to store phone book entries
struct phone_entry {
    char name[50];
    char phone_number[PHONE_NUMBER_LENGTH];
};

// Function to initialize the phone book
void init_phone_book(struct phone_entry** phone_book) {
    int i;
    for (i = 0; i < PHONE_BOOK_SIZE; i++) {
        phone_book[i] = malloc(sizeof(struct phone_entry));
        memset(phone_book[i]->name, 0, 50);
        memset(phone_book[i]->phone_number, 0, PHONE_NUMBER_LENGTH);
    }
}

// Function to add a new entry to the phone book
void add_entry(struct phone_entry** phone_book, char* name, char* phone_number) {
    int i;
    for (i = 0; i < PHONE_BOOK_SIZE; i++) {
        if (strcmp(phone_book[i]->name, name) == 0) {
            // Entry already exists, update the phone number
            strcpy(phone_book[i]->phone_number, phone_number);
            return;
        }
    }
    // Entry does not exist, add a new one
    phone_book[i] = malloc(sizeof(struct phone_entry));
    strcpy(phone_book[i]->name, name);
    strcpy(phone_book[i]->phone_number, phone_number);
}

// Function to search the phone book for a specific name
struct phone_entry* search_phone_book(struct phone_entry** phone_book, char* name) {
    int i;
    for (i = 0; i < PHONE_BOOK_SIZE; i++) {
        if (strcmp(phone_book[i]->name, name) == 0) {
            return phone_book[i];
        }
    }
    return NULL;
}

// Function to remove an entry from the phone book
void remove_entry(struct phone_entry** phone_book, char* name) {
    int i;
    for (i = 0; i < PHONE_BOOK_SIZE; i++) {
        if (strcmp(phone_book[i]->name, name) == 0) {
            free(phone_book[i]);
            phone_book[i] = NULL;
            return;
        }
    }
}

int main() {
    struct phone_entry** phone_book;
    init_phone_book(&phone_book);

    // Add some entries to the phone book
    add_entry(phone_book, "John Doe", "555-1234");
    add_entry(phone_book, "Jane Smith", "555-5678");
    add_entry(phone_book, "Bob Johnson", "555-9012");

    // Search the phone book for a specific name
    struct phone_entry* entry = search_phone_book(phone_book, "Jane Smith");
    if (entry != NULL) {
        printf("Found phone number for Jane Smith: %s\n", entry->phone_number);
    } else {
        printf("No phone number found for Jane Smith\n");
    }

    // Remove an entry from the phone book
    remove_entry(phone_book, "John Doe");

    // Print the remaining entries in the phone book
    for (int i = 0; i < PHONE_BOOK_SIZE; i++) {
        if (phone_book[i] != NULL) {
            printf("%d. %s %s\n", i + 1, phone_book[i]->name, phone_book[i]->phone_number);
        }
    }

    return 0;
}