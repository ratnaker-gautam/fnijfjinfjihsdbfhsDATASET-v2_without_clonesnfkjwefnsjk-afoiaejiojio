//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define PHONE_BOOK_SIZE 1000
#define PHONE_NUMBER_SIZE 10

// Structure to store phone book entries
typedef struct {
    char name[50];
    char phone_number[PHONE_NUMBER_SIZE];
} phone_book_entry;

// Function to initialize the phone book
void initialize_phone_book(phone_book_entry **phone_book) {
    int i;
    for (i = 0; i < PHONE_BOOK_SIZE; i++) {
        phone_book[i] = (phone_book_entry *)malloc(sizeof(phone_book_entry));
        if (phone_book[i] == NULL) {
            printf("Error: Unable to allocate memory for phone book entry %d\n", i);
            exit(EXIT_FAILURE);
        }
        memset(phone_book[i]->name, 0, 50);
        memset(phone_book[i]->phone_number, 0, PHONE_NUMBER_SIZE);
    }
}

// Function to add a new entry to the phone book
void add_entry_to_phone_book(phone_book_entry **phone_book, const char *name, const char *phone_number) {
    int i;
    for (i = 0; i < PHONE_BOOK_SIZE; i++) {
        if (strcmp(phone_book[i]->name, name) == 0) {
            // Entry already exists, update the phone number
            strcpy(phone_book[i]->phone_number, phone_number);
            return;
        }
    }
    // Entry does not exist, add a new one
    phone_book[i] = (phone_book_entry *)malloc(sizeof(phone_book_entry));
    if (phone_book[i] == NULL) {
        printf("Error: Unable to allocate memory for phone book entry %d\n", i);
        exit(EXIT_FAILURE);
    }
    strcpy(phone_book[i]->name, name);
    strcpy(phone_book[i]->phone_number, phone_number);
}

// Function to search the phone book for a specific name
int search_phone_book(phone_book_entry **phone_book, const char *name) {
    int i;
    for (i = 0; i < PHONE_BOOK_SIZE; i++) {
        if (strcmp(phone_book[i]->name, name) == 0) {
            return i;
        }
    }
    return -1;
}

// Function to print the phone book
void print_phone_book(phone_book_entry **phone_book) {
    int i;
    for (i = 0; i < PHONE_BOOK_SIZE; i++) {
        printf("%d: %s %s\n", i, phone_book[i]->name, phone_book[i]->phone_number);
    }
}

int main() {
    phone_book_entry **phone_book;
    initialize_phone_book(&phone_book);

    // Add some entries to the phone book
    add_entry_to_phone_book(phone_book, "John Doe", "555-1234");
    add_entry_to_phone_book(phone_book, "Jane Doe", "555-5678");
    add_entry_to_phone_book(phone_book, "Bob Smith", "555-9012");

    // Search the phone book for a specific name
    int index = search_phone_book(phone_book, "Jane Doe");
    if (index != -1) {
        printf("Jane Doe's phone number is %s\n", phone_book[index]->phone_number);
    } else {
        printf("Jane Doe is not in the phone book\n");
    }

    // Print the phone book
    print_phone_book(phone_book);

    return 0;
}