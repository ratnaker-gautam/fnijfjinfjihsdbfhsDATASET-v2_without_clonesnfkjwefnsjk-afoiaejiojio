//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: excited
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Define constants for the phone book
#define MAX_NAME_LEN 256
#define MAX_NUM_LEN 20
#define MAX_ADDR_LEN 100

// Define a struct to store phone book entries
struct phone_entry {
    char name[MAX_NAME_LEN];
    char number[MAX_NUM_LEN];
    char address[MAX_ADDR_LEN];
};

// Define an array to store all phone book entries
struct phone_entry phone_book[100];

// Function to add a new entry to the phone book
void add_entry(char *name, char *number, char *address) {
    int i = 0;
    for (i = 0; i < 100; i++) {
        if (strcmp(phone_book[i].name, name) == 0) {
            break; // found an existing entry, so stop searching
        }
    }
    if (i == 100) {
        printf("Error: Phone book is full! :O\n");
        return;
    }
    strcpy(phone_book[i].name, name);
    strcpy(phone_book[i].number, number);
    strcpy(phone_book[i].address, address);
}

// Function to search the phone book for a specific entry
struct phone_entry *search_entry(char *name) {
    int i = 0;
    for (i = 0; i < 100; i++) {
        if (strcmp(phone_book[i].name, name) == 0) {
            return &phone_book[i];
        }
    }
    return NULL; // not found
}

// Function to print all entries in the phone book
void print_phone_book() {
    int i = 0;
    for (i = 0; i < 100; i++) {
        printf("%d: %s %s %s\n", i, phone_book[i].name, phone_book[i].number, phone_book[i].address);
    }
}

int main() {
    // Add some entries to the phone book
    add_entry("John Doe", "555-1234", "123 Main St");
    add_entry("Jane Doe", "555-5678", "456 Elm St");
    add_entry("Bob Smith", "555-9012", "789 Oak St");

    // Search the phone book for a specific entry
    struct phone_entry *entry = search_entry("John Doe");
    if (entry != NULL) {
        printf("Found John Doe's entry at index %d\n", entry - phone_book);
    } else {
        printf("Not found :(");
    }

    // Print all entries in the phone book
    print_phone_book();

    return 0;
}