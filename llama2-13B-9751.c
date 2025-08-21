//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_NAME_LENGTH 50
#define MAX_PHONE_NUMBER_LENGTH 20

// Define a struct to represent a phone book entry
struct phone_book_entry {
    char name[MAX_NAME_LENGTH];
    char phone_number[MAX_PHONE_NUMBER_LENGTH];
};

// Define a function to generate a random phone book entry
struct phone_book_entry generate_entry() {
    // Generate a random name
    char name[MAX_NAME_LENGTH];
    for (int i = 0; i < MAX_NAME_LENGTH; i++) {
        name[i] = 'a' + (rand() % 26);
    }

    // Generate a random phone number
    char phone_number[MAX_PHONE_NUMBER_LENGTH];
    for (int i = 0; i < MAX_PHONE_NUMBER_LENGTH; i++) {
        phone_number[i] = '0' + (rand() % 10);
    }

    // Create a new phone book entry
    struct phone_book_entry entry = {name, phone_number};

    return entry;
}

// Define a function to print a phone book entry
void print_entry(struct phone_book_entry entry) {
    printf("Name: %s\nPhone Number: %s\n", entry.name, entry.phone_number);
}

// Define the main function
int main() {
    // Create an array to store the phone book entries
    struct phone_book_entry entries[10];

    // Initialize the array with random entries
    for (int i = 0; i < 10; i++) {
        entries[i] = generate_entry();
    }

    // Print the entries
    for (int i = 0; i < 10; i++) {
        print_entry(entries[i]);
    }

    return 0;
}