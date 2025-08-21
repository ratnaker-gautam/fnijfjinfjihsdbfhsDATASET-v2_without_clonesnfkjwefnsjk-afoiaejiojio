//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: minimalist
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Define a struct to represent a phone number
struct phone_number {
    char name[20];
    char number[10];
};

// Define a function to insert a new phone number into the phone book
void insert(struct phone_number *phone_book, int size, const char *name, const char *number) {
    int i;

    // Check if the phone book is full
    if (size == 0) {
        printf("Phone book is full, cannot insert new entry\n");
        return;
    }

    // Search for an empty slot in the phone book
    for (i = 0; i < size; i++) {
        if (phone_book[i].name[0] == '\0') {
            break;
        }
    }

    // Insert the new entry into the phone book
    strcpy(phone_book[i].name, name);
    strcpy(phone_book[i].number, number);

    // Update the size of the phone book
    size++;
}

// Define a function to search for a phone number in the phone book
struct phone_number *search(struct phone_number *phone_book, int size, const char *name) {
    int i;

    // Search for the name in the phone book
    for (i = 0; i < size; i++) {
        if (strcmp(phone_book[i].name, name) == 0) {
            return &phone_book[i];
        }
    }

    // If the name is not found, return a null pointer
    return NULL;
}

// Define a function to print all the phone numbers in the phone book
void print(struct phone_number *phone_book, int size) {
    int i;

    // Print each phone number in the phone book
    for (i = 0; i < size; i++) {
        printf("%s: %s\n", phone_book[i].name, phone_book[i].number);
    }
}

int main() {
    // Define a phone book with a capacity of 10 entries
    struct phone_number phone_book[10];

    // Insert some phone numbers into the phone book
    insert(phone_book, 10, "John Doe", "555-1234");
    insert(phone_book, 10, "Jane Doe", "555-5678");
    insert(phone_book, 10, "Bob Smith", "555-9012");

    // Search for a phone number in the phone book
    struct phone_number *entry = search(phone_book, 10, "Jane Doe");

    // Print all the phone numbers in the phone book
    print(phone_book, 10);

    return 0;
}