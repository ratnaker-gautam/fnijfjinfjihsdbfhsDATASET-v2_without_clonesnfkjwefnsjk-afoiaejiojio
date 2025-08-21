//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: invasive
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define PHONE_BOOK_SIZE 100
#define NAME_LENGTH 20
#define PHONE_NUMBER_LENGTH 10

// Structure to store phone book entries
typedef struct {
    char name[NAME_LENGTH];
    char phone_number[PHONE_NUMBER_LENGTH];
} phone_book_entry_t;

// Function to initialize the phone book
void init_phone_book(phone_book_entry_t *phone_book, int size) {
    int i;
    for (i = 0; i < size; i++) {
        phone_book[i].name[0] = '\0';
        phone_book[i].phone_number[0] = '\0';
    }
}

// Function to add a new entry to the phone book
void add_entry(phone_book_entry_t *phone_book, char *name, char *phone_number) {
    int i;
    for (i = 0; i < PHONE_BOOK_SIZE; i++) {
        if (strcmp(phone_book[i].name, name) == 0) {
            // Entry already exists, do nothing
            return;
        }
    }
    // Entry does not exist, add it to the end of the list
    strcpy(phone_book[i].name, name);
    strcpy(phone_book[i].phone_number, phone_number);
}

// Function to search for an entry in the phone book
int search_entry(phone_book_entry_t *phone_book, char *name) {
    int i;
    for (i = 0; i < PHONE_BOOK_SIZE; i++) {
        if (strcmp(phone_book[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

// Function to remove an entry from the phone book
void remove_entry(phone_book_entry_t *phone_book, int index) {
    if (index < PHONE_BOOK_SIZE) {
        strcpy(phone_book[index].name, "");
        strcpy(phone_book[index].phone_number, "");
    }
}

int main() {
    phone_book_entry_t phone_book[PHONE_BOOK_SIZE];
    init_phone_book(phone_book, PHONE_BOOK_SIZE);

    // Add some entries to the phone book
    add_entry(phone_book, "John Doe", "555-1234");
    add_entry(phone_book, "Jane Doe", "555-5678");
    add_entry(phone_book, "Bob Smith", "555-9012");

    // Search for an entry in the phone book
    int index = search_entry(phone_book, "John Doe");
    if (index != -1) {
        printf("Found John Doe at index %d\n", index);
    } else {
        printf("Did not find John Doe\n");
    }

    // Remove an entry from the phone book
    remove_entry(phone_book, 1);

    // Print the remaining entries in the phone book
    for (int i = 0; i < PHONE_BOOK_SIZE; i++) {
        printf("%d: %s %s\n", i, phone_book[i].name, phone_book[i].phone_number);
    }

    return 0;
}