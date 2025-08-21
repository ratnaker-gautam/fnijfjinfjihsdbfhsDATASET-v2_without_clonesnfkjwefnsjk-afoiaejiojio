//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define a struct for a phone book entry
typedef struct {
    int id;
    char name[50];
    char number[20];
} phone_book_entry;

// Define an array to store the phone book entries
phone_book_entry phone_book[100];

// Function to add an entry to the phone book
void add_entry(int id, char name[50], char number[20]) {
    int i = 0;
    for (i = 0; i < 100; i++) {
        if (strcmp(phone_book[i].name, name) != 0) {
            break;
        }
    }
    if (i == 100) {
        printf("Phone book is full, cannot add more entries!\n");
        return;
    }
    phone_book[i].id = id;
    strcpy(phone_book[i].name, name);
    strcpy(phone_book[i].number, number);
}

// Function to search for an entry in the phone book
phone_book_entry* search_entry(char name[50]) {
    int i = 0;
    for (i = 0; i < 100; i++) {
        if (strcmp(phone_book[i].name, name) == 0) {
            return &phone_book[i];
        }
    }
    return NULL;
}

// Function to delete an entry from the phone book
void delete_entry(int id) {
    int i = 0;
    for (i = 0; i < 100; i++) {
        if (phone_book[i].id == id) {
            break;
        }
    }
    if (i == 100) {
        printf("Entry not found in phone book!\n");
        return;
    }
    memmove(&phone_book[i], &phone_book[i + 1], (100 - i) * sizeof(phone_book_entry));
    phone_book[100 - 1].id = id;
}

int main() {
    // Add some entries to the phone book
    add_entry(1, "John Doe", "555-1234");
    add_entry(2, "Jane Doe", "555-2345");
    add_entry(3, "Bob Smith", "555-3456");

    // Search for an entry in the phone book
    phone_book_entry* entry = search_entry("Jane Doe");
    if (entry != NULL) {
        printf("Jane Doe's phone number is: %s\n", entry->number);
    } else {
        printf("Entry not found in phone book!\n");
    }

    // Delete an entry from the phone book
    delete_entry(2);

    return 0;
}