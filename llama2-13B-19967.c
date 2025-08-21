//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define PHONE_BOOK_SIZE 100
#define MAX_NAME_LENGTH 50
#define MAX_PHONE_NUMBER_LENGTH 20

// Structure to store a phone book entry
typedef struct {
    char name[MAX_NAME_LENGTH];
    char phone_number[MAX_PHONE_NUMBER_LENGTH];
} phone_book_entry;

// Function to initialize the phone book
void init_phone_book(phone_book_entry *phone_book, int size) {
    int i;
    for (i = 0; i < size; i++) {
        phone_book[i].name[0] = '\0';
        phone_book[i].phone_number[0] = '\0';
    }
}

// Function to add a new entry to the phone book
void add_entry(phone_book_entry *phone_book, char *name, char *phone_number) {
    int i;
    for (i = 0; i < PHONE_BOOK_SIZE; i++) {
        if (strlen(phone_book[i].name) == 0) {
            strcpy(phone_book[i].name, name);
            strcpy(phone_book[i].phone_number, phone_number);
            break;
        }
    }
}

// Function to search for a phone number in the phone book
int search_phone_number(phone_book_entry *phone_book, char *phone_number) {
    int i;
    for (i = 0; i < PHONE_BOOK_SIZE; i++) {
        if (strcmp(phone_book[i].phone_number, phone_number) == 0) {
            return i;
        }
    }
    return -1;
}

// Function to remove an entry from the phone book
void remove_entry(phone_book_entry *phone_book, int index) {
    if (index < PHONE_BOOK_SIZE) {
        strcpy(phone_book[index].name, "");
        strcpy(phone_book[index].phone_number, "");
    }
}

// Function to display the phone book
void display_phone_book(phone_book_entry *phone_book) {
    int i;
    for (i = 0; i < PHONE_BOOK_SIZE; i++) {
        printf("%d: %s %s\n", i, phone_book[i].name, phone_book[i].phone_number);
    }
}

int main() {
    phone_book_entry phone_book[PHONE_BOOK_SIZE];
    init_phone_book(phone_book, PHONE_BOOK_SIZE);

    // Add some entries to the phone book
    add_entry(phone_book, "John Doe", "555-1234");
    add_entry(phone_book, "Jane Doe", "555-5678");
    add_entry(phone_book, "Bob Smith", "555-9012");

    // Search for a phone number
    int index = search_phone_number(phone_book, "555-5678");
    if (index != -1) {
        printf("Found phone number %s at index %d\n", phone_book[index].phone_number, index);
    } else {
        printf("Phone number not found\n");
    }

    // Remove an entry
    remove_entry(phone_book, 1);

    // Display the phone book
    display_phone_book(phone_book);

    return 0;
}