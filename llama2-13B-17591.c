//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: cheerful
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Definition of a phone book structure
struct phone_book {
    char name[50];    // Name of the person
    char number[20];  // Phone number of the person
};

// Function to initialize a phone book
void init_phone_book(struct phone_book *book) {
    book->name[0] = '\0';
    book->number[0] = '\0';
}

// Function to add a new entry to the phone book
void add_entry(struct phone_book *book, char *name, char *number) {
    strcpy(book->name, name);
    strcpy(book->number, number);
}

// Function to search for a specific entry in the phone book
struct phone_book *search_entry(struct phone_book *book, char *name) {
    int i;
    for (i = 0; i < 10; i++) {
        if (strcmp(book->name, name) == 0) {
            return book;
        }
        book++;
    }
    return NULL;
}

// Function to display all entries in the phone book
void display_entries(struct phone_book *book) {
    int i;
    for (i = 0; i < 10; i++) {
        printf("%s %s\n", book->name, book->number);
        book++;
    }
}

int main() {
    struct phone_book book[10];
    char name[50];
    char number[20];

    // Initialize the phone book
    init_phone_book(book);

    // Add some entries to the phone book
    add_entry(book, "John Doe", "555-1234");
    add_entry(book, "Jane Smith", "555-5678");
    add_entry(book, "Bob Johnson", "555-9012");

    // Search for an entry in the phone book
    struct phone_book *found = search_entry(book, "John Doe");
    if (found != NULL) {
        printf("Found John Doe's number: %s\n", found->number);
    } else {
        printf("No such entry in the phone book\n");
    }

    // Display all entries in the phone book
    display_entries(book);

    return 0;
}