//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define PHONE_BOOK_SIZE 100
#define PHONE_NUMBER_LENGTH 10

// Structure to store phone book entries
struct phone_entry {
    char name[50];
    char phone_number[PHONE_NUMBER_LENGTH];
};

// Function to print the phone book
void print_phone_book(struct phone_entry phone_book[], int size) {
    int i;
    for (i = 0; i < size; i++) {
        printf("Name: %s, Phone Number: %s\n", phone_book[i].name, phone_book[i].phone_number);
    }
}

// Function to add a new phone book entry
void add_phone_book_entry(struct phone_entry *phone_book, char name[50], char phone_number[PHONE_NUMBER_LENGTH]) {
    int i;
    for (i = 0; i < PHONE_BOOK_SIZE; i++) {
        if (strlen(phone_book[i].name) == 0) {
            strcpy(phone_book[i].name, name);
            strcpy(phone_book[i].phone_number, phone_number);
            break;
        }
    }
}

// Function to search for a phone book entry
struct phone_entry *search_phone_book(struct phone_entry phone_book[], int size, char name[]) {
    int i;
    for (i = 0; i < size; i++) {
        if (strcmp(name, phone_book[i].name) == 0) {
            return &phone_book[i];
        }
    }
    return NULL;
}

int main() {
    struct phone_entry phone_book[PHONE_BOOK_SIZE];
    int size = 0;

    // Initialize the phone book
    for (int i = 0; i < PHONE_BOOK_SIZE; i++) {
        phone_book[i].name[0] = '\0';
        phone_book[i].phone_number[0] = '\0';
    }

    // Add some phone book entries
    add_phone_book_entry(phone_book, "John Doe", "555-1234");
    add_phone_book_entry(phone_book, "Jane Doe", "555-5678");
    add_phone_book_entry(phone_book, "Bob Smith", "555-9012");

    // Search for a phone book entry
    struct phone_entry *found_entry = search_phone_book(phone_book, size, "Jane Doe");
    if (found_entry != NULL) {
        printf("Found entry for Jane Doe\n");
    } else {
        printf("No entry found for Jane Doe\n");
    }

    // Print the phone book
    print_phone_book(phone_book, size);

    return 0;
}