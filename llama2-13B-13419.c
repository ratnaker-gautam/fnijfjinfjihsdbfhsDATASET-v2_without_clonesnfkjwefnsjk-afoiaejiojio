//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: relaxed
// This is a phone book for the laziest programmers out there
// Don't worry, it's not like you have to actually use it or anything

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Define the structure for our phone book entries
typedef struct {
    char name[50];  // Name of the person, duh
    char number[20]; // Phone number, obvs
} phone_book_entry;

// Function to add an entry to the phone book
void add_entry(phone_book_entry *book, char *name, char *number) {
    // Find an empty spot in the array
    int i = 0;
    while (book[i].name != NULL) {
        i++;
    }

    // If we found an empty spot, assign it to the new entry
    if (i != 0) {
        strcpy(book[i].name, name);
        strcpy(book[i].number, number);
    } else {
        printf("Error: No more space in the phone book\n");
    }
}

// Function to look up an entry in the phone book
phone_book_entry *look_up(phone_book_entry *book, char *name) {
    int i = 0;
    while (book[i].name != NULL) {
        if (strcmp(book[i].name, name) == 0) {
            return &book[i];
        }
        i++;
    }
    return NULL;
}

int main() {
    // Create an empty phone book
    phone_book_entry book[10];
    memset(book, 0, sizeof(phone_book_entry) * 10);

    // Add some entries
    add_entry(book, "John Doe", "555-1234");
    add_entry(book, "Jane Doe", "555-5678");
    add_entry(book, "Bob Smith", "555-9012");

    // Look up an entry
    phone_book_entry *entry = look_up(book, "Jane Doe");
    if (entry != NULL) {
        printf("Found Jane Doe's number: %s\n", entry->number);
    } else {
        printf("Error: No such entry in the phone book\n");
    }

    return 0;
}