//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define PHONE_BOOK_SIZE 1000
#define PHONE_NUMBER_LENGTH 10

// Structure to store phone book entries
typedef struct {
    char name[50];  // Name of the person
    char phone_number[PHONE_NUMBER_LENGTH];  // Phone number of the person
} phone_book_entry_t;

// Array to store phone book entries
phone_book_entry_t phone_book[PHONE_BOOK_SIZE];

// Function to add a new entry to the phone book
void add_entry(char *name, char *phone_number) {
    int i = 0;
    for (i = 0; i < PHONE_BOOK_SIZE; i++) {
        if (strcmp(phone_book[i].name, name) != 0) {
            break;
        }
    }
    if (i == PHONE_BOOK_SIZE) {
        printf("Phone book is full, cannot add new entry\n");
        return;
    }
    strcpy(phone_book[i].name, name);
    strcpy(phone_book[i].phone_number, phone_number);
}

// Function to search for a phone number in the phone book
int search_phone_number(char *phone_number) {
    int i = 0;
    for (i = 0; i < PHONE_BOOK_SIZE; i++) {
        if (strcmp(phone_book[i].phone_number, phone_number) == 0) {
            return i;
        }
    }
    return -1;
}

// Function to print the phone book
void print_phone_book() {
    int i = 0;
    for (i = 0; i < PHONE_BOOK_SIZE; i++) {
        printf("%d: %s %s\n", i, phone_book[i].name, phone_book[i].phone_number);
    }
}

// Main function
int main() {
    // Initialize the phone book
    for (int i = 0; i < PHONE_BOOK_SIZE; i++) {
        strcpy(phone_book[i].name, "");
        strcpy(phone_book[i].phone_number, "");
    }

    // Add some entries to the phone book
    add_entry("John Doe", "555-1234");
    add_entry("Jane Doe", "555-5678");
    add_entry("Bob Smith", "555-9012");

    // Search for a phone number in the phone book
    int phone_number_index = search_phone_number("555-5678");
    if (phone_number_index != -1) {
        printf("Phone number found at index %d\n", phone_number_index);
    } else {
        printf("Phone number not found\n");
    }

    // Print the phone book
    print_phone_book();

    return 0;
}