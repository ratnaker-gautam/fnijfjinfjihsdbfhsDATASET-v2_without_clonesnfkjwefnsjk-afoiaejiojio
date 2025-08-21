//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <time.h>

#define PHONE_BOOK_SIZE 100
#define NAME_MAX_LENGTH 50
#define PHONE_MAX_LENGTH 20

// Structure to store phone book entries
typedef struct {
    char name[NAME_MAX_LENGTH];
    char phone[PHONE_MAX_LENGTH];
} phone_entry_t;

// Function to initialize the phone book
void init_phone_book(phone_entry_t* book) {
    int i;
    for (i = 0; i < PHONE_BOOK_SIZE; i++) {
        book[i].name[0] = '\0';
        book[i].phone[0] = '\0';
    }
}

// Function to add a new entry to the phone book
void add_entry(phone_entry_t* book, const char* name, const char* phone) {
    int i;
    for (i = 0; i < PHONE_BOOK_SIZE; i++) {
        if (strcmp(book[i].name, name) == 0) {
            // Entry already exists, update the phone number
            strcpy(book[i].phone, phone);
            return;
        }
    }
    // Entry does not exist, add a new one
    strcpy(book[i].name, name);
    strcpy(book[i].phone, phone);
    i++;
}

// Function to search for an entry in the phone book
int search_entry(phone_entry_t* book, const char* name) {
    int i;
    for (i = 0; i < PHONE_BOOK_SIZE; i++) {
        if (strcmp(book[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

// Function to delete an entry from the phone book
void delete_entry(phone_entry_t* book, int index) {
    if (index < 0 || index >= PHONE_BOOK_SIZE) {
        return;
    }
    strcpy(book[index].name, "");
    strcpy(book[index].phone, "");
}

// Function to display the phone book
void display_phone_book(phone_entry_t* book) {
    int i;
    for (i = 0; i < PHONE_BOOK_SIZE; i++) {
        printf("%d. %s %s\n", i + 1, book[i].name, book[i].phone);
    }
}

int main() {
    phone_entry_t book[PHONE_BOOK_SIZE];
    init_phone_book(book);

    // Add some entries to the phone book
    add_entry(book, "John Doe", "555-1234");
    add_entry(book, "Jane Doe", "555-5678");
    add_entry(book, "Bob Smith", "555-9012");

    // Search for an entry in the phone book
    int index = search_entry(book, "Jane Doe");
    if (index != -1) {
        printf("Jane Doe's phone number is %s\n", book[index].phone);
    } else {
        printf("Jane Doe is not in the phone book\n");
    }

    // Delete an entry from the phone book
    delete_entry(book, 1);

    // Display the phone book
    display_phone_book(book);

    return 0;
}