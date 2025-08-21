//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the phone book structure
typedef struct {
    char name[50];
    char number[20];
} phone_book;

// Define a function to add a new entry to the phone book
void add_entry(phone_book *book, char *name, char *number) {
    // Check if the name already exists in the book
    int i;
    for (i = 0; i < 100; i++) {
        if (strcmp(book[i].name, name) == 0) {
            printf("Oops, %s already exists in the phone book!", name);
            return;
        }
    }

    // If the name doesn't exist, add it to the book
    strcpy(book[i].name, name);
    strcpy(book[i].number, number);
    i++;
    printf("Added %s with number %s to the phone book!\n", name, number);
}

// Define a function to look up a number in the phone book
char *lookup_number(phone_book *book, char *number) {
    int i;
    for (i = 0; i < 100; i++) {
        if (strcmp(book[i].number, number) == 0) {
            return book[i].name;
        }
    }

    // If the number doesn't exist, return a funny message
    printf("Sorry, %s is not in the phone book! Maybe they're hiding under a rock?\n", number);
    return NULL;
}

int main() {
    phone_book book[100];
    char name[50];
    char number[20];

    // Add some entries to the phone book
    add_entry(&book, "John", "555-1234");
    add_entry(&book, "Jane", "555-5678");
    add_entry(&book, "Bob", "555-9012");

    // Look up some numbers in the phone book
    printf("Looking up %s...\n", "555-1234");
    char *result = lookup_number(book, "555-1234");
    printf("Found %s\n", result);

    printf("Looking up %s...\n", "555-5678");
    result = lookup_number(book, "555-5678");
    printf("Found %s\n", result);

    printf("Looking up %s...\n", "555-9012");
    result = lookup_number(book, "555-9012");
    printf("Found %s\n", result);

    return 0;
}