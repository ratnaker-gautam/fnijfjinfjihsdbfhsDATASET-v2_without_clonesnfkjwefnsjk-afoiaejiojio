//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define PHONE_BOOK_SIZE 100
#define PHONE_NUMBER_LENGTH 10

// Declare a struct to store phone book entries
struct phone_book_entry {
    char name[50];
    char phone_number[PHONE_NUMBER_LENGTH];
};

// Declare an array to store phone book entries
struct phone_book_entry phone_book[PHONE_BOOK_SIZE];

// Function to insert a new phone book entry
void insert_entry(char *name, char *phone_number) {
    int i;
    for (i = 0; i < PHONE_BOOK_SIZE; i++) {
        if (strcmp(phone_book[i].name, name) == 0) {
            // Entry already exists, update the phone number
            strcpy(phone_book[i].phone_number, phone_number);
            return;
        }
    }
    // Entry does not exist, add it to the end of the array
    strcpy(phone_book[i].name, name);
    strcpy(phone_book[i].phone_number, phone_number);
    i++;
}

// Function to search for a phone book entry
struct phone_book_entry *search_entry(char *name) {
    int i;
    for (i = 0; i < PHONE_BOOK_SIZE; i++) {
        if (strcmp(phone_book[i].name, name) == 0) {
            return &phone_book[i];
        }
    }
    return NULL;
}

// Function to print all phone book entries
void print_entries() {
    int i;
    for (i = 0; i < PHONE_BOOK_SIZE; i++) {
        printf("%s: %s\n", phone_book[i].name, phone_book[i].phone_number);
    }
}

int main() {
    srand(time(NULL));

    // Insert some entries
    insert_entry("John Doe", "555-1234");
    insert_entry("Jane Doe", "555-5678");
    insert_entry("Bob Smith", "555-9012");

    // Search for an entry
    struct phone_book_entry *entry = search_entry("Jane Doe");
    if (entry != NULL) {
        printf("Found Jane Doe's number: %s\n", entry->phone_number);
    } else {
        printf("Could not find Jane Doe's number\n");
    }

    // Print all entries
    print_entries();

    return 0;
}