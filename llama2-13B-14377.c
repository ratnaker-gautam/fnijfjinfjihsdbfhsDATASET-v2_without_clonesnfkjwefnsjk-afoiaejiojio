//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define PHONE_BOOK_SIZE 1000
#define PHONE_NUMBER_SIZE 10

// Structure to store phone book entries
typedef struct {
    char name[50];
    char number[10];
    int frequency;
} phone_book_entry;

// Function to initialize the phone book
void init_phone_book(phone_book_entry** book) {
    int i, j;
    for (i = 0; i < PHONE_BOOK_SIZE; i++) {
        book[i] = calloc(1, sizeof(phone_book_entry));
        for (j = 0; j < PHONE_NUMBER_SIZE; j++) {
            book[i]->number[j] = '0' + (rand() % 10);
        }
        book[i]->frequency = rand() % 100;
    }
}

// Function to add a new entry to the phone book
void add_entry(phone_book_entry** book, char* name, char* number) {
    int i;
    for (i = 0; i < PHONE_BOOK_SIZE; i++) {
        if (strcmp(book[i]->name, name) != 0) {
            break;
        }
    }
    if (i == PHONE_BOOK_SIZE) {
        printf("Phone book is full! cannot add %s %s\n", name, number);
        return;
    }
    strcpy(book[i]->name, name);
    strcpy(book[i]->number, number);
    book[i]->frequency += rand() % 10;
}

// Function to search the phone book for a specific entry
phone_book_entry* search_entry(phone_book_entry** book, char* name) {
    int i;
    for (i = 0; i < PHONE_BOOK_SIZE; i++) {
        if (strcmp(book[i]->name, name) == 0) {
            return book[i];
        }
    }
    return NULL;
}

// Function to delete an entry from the phone book
void delete_entry(phone_book_entry** book, char* name) {
    int i;
    for (i = 0; i < PHONE_BOOK_SIZE; i++) {
        if (strcmp(book[i]->name, name) == 0) {
            // Found the entry, let's delete it
            memset(book[i], 0, sizeof(phone_book_entry));
            break;
        }
    }
}

int main() {
    phone_book_entry** book;
    init_phone_book(&book);

    // Add some entries to the phone book
    add_entry(book, "John Doe", "555-1234");
    add_entry(book, "Jane Doe", "555-5678");
    add_entry(book, "Bob Smith", "555-9012");

    // Search the phone book for a specific entry
    phone_book_entry* entry = search_entry(book, "Jane Doe");
    if (entry != NULL) {
        printf("Found Jane Doe's number: %s\n", entry->number);
    } else {
        printf("Could not find Jane Doe's number\n");
    }

    // Delete an entry from the phone book
    delete_entry(book, "Bob Smith");

    return 0;
}