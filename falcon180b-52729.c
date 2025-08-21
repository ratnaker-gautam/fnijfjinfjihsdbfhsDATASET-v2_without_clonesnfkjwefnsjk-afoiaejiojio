//Falcon-180B DATASET v1.0 Category: Phone Book ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the structure of a phone book entry
typedef struct {
    char name[51];
    char phone_number[16];
} PhoneBookEntry;

// Define the phone book
#define PHONE_BOOK_SIZE 100
PhoneBookEntry phone_book[PHONE_BOOK_SIZE];
int phone_book_size = 0;

// Function to add a new entry to the phone book
void add_entry(char* name, char* phone_number) {
    if (phone_book_size >= PHONE_BOOK_SIZE) {
        printf("Phone book is full.\n");
        return;
    }

    strcpy(phone_book[phone_book_size].name, name);
    strcpy(phone_book[phone_book_size].phone_number, phone_number);

    phone_book_size++;
}

// Function to search for an entry in the phone book
int search_entry(char* name) {
    for (int i = 0; i < phone_book_size; i++) {
        if (strcmp(phone_book[i].name, name) == 0) {
            return i;
        }
    }

    return -1;
}

// Function to print the phone book
void print_phone_book() {
    printf("Phone Book:\n");
    for (int i = 0; i < phone_book_size; i++) {
        printf("%s - %s\n", phone_book[i].name, phone_book[i].phone_number);
    }
}

int main() {
    // Add some entries to the phone book
    add_entry("John Doe", "123-456-7890");
    add_entry("Jane Doe", "987-654-3210");

    // Search for an entry
    int index = search_entry("John Doe");
    if (index!= -1) {
        printf("Found entry for %s at index %d.\n", "John Doe", index);
    } else {
        printf("Entry not found.\n");
    }

    // Print the phone book
    print_phone_book();

    return 0;
}