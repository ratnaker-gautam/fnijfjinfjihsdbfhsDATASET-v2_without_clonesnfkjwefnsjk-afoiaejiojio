//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: retro
// Retro Phone Book v1.0 - A blast from the past! 📞💻

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define PHONE_BOOK_SIZE 100
#define NAME_MAX_LENGTH 20
#define PHONE_NUMBER_MAX_LENGTH 10

// Structure to store phone book entries
typedef struct {
    char name[NAME_MAX_LENGTH];
    char phone_number[PHONE_NUMBER_MAX_LENGTH];
} phone_book_entry;

// Function to print the phone book
void print_phone_book(phone_book_entry phone_book[], int size) {
    int i;
    for (i = 0; i < size; i++) {
        printf("%d. %s (%s)\n", i + 1, phone_book[i].name, phone_book[i].phone_number);
    }
}

// Function to add a new entry to the phone book
void add_entry(phone_book_entry *phone_book, char name[], char phone_number[]) {
    int i;
    for (i = 0; i < PHONE_BOOK_SIZE; i++) {
        if (strlen(name) < NAME_MAX_LENGTH && strlen(phone_number) < PHONE_NUMBER_MAX_LENGTH) {
            strcpy(phone_book[i].name, name);
            strcpy(phone_book[i].phone_number, phone_number);
            break;
        }
    }
}

int main() {
    phone_book_entry phone_book[PHONE_BOOK_SIZE];
    int i;

    // Print the phone book
    print_phone_book(phone_book, PHONE_BOOK_SIZE);

    // Add some new entries
    add_entry(phone_book, "John Doe", "555-1234");
    add_entry(phone_book, "Jane Doe", "555-5678");
    add_entry(phone_book, "Bob Smith", "555-9012");

    // Print the phone book again
    print_phone_book(phone_book, PHONE_BOOK_SIZE);

    return 0;
}