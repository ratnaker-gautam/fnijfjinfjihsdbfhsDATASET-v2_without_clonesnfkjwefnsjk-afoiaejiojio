//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define the size of the phone book
#define PHONE_BOOK_SIZE 100

// Define the structure for a phone number
typedef struct {
    char name[50];  // Name of the person
    char number[20]; // Phone number
} phone_number;

// Define the phone book
phone_number phone_book[PHONE_BOOK_SIZE];

// Function to add a new phone number to the phone book
void add_phone_number(char *name, char *number) {
    int i; // Iterator for finding an empty slot

    for (i = 0; i < PHONE_BOOK_SIZE; i++) {
        if (phone_book[i].name[0] == '\0') {
            strcpy(phone_book[i].name, name);
            strcpy(phone_book[i].number, number);
            break; // Found an empty slot, break out of the loop
        }
    }

    if (i == PHONE_BOOK_SIZE) {
        printf("Error! Phone book is full.\n");
        return; // If the phone book is full, do not add the new number
    }
}

// Function to search for a phone number in the phone book
phone_number *search_phone_number(char *name) {
    int i; // Iterator for searching the phone book

    for (i = 0; i < PHONE_BOOK_SIZE; i++) {
        if (strcmp(phone_book[i].name, name) == 0) {
            return &phone_book[i]; // Return the found phone number
        }
    }

    return NULL; // If the name is not found, return NULL
}

// Function to print all the phone numbers in the phone book
void print_phone_book() {
    int i; // Iterator for printing the phone book

    for (i = 0; i < PHONE_BOOK_SIZE; i++) {
        printf("%d. %s %s\n", i + 1, phone_book[i].name, phone_book[i].number);
    }
}

int main() {
    // Add some phone numbers to the phone book
    add_phone_number("Sir Lancelot", "0123456789");
    add_phone_number("Lady Guinevere", "9876543210");
    add_phone_number("Sir Gawain", "4567890123");

    // Search for a phone number in the phone book
    phone_number *sir_lancelot = search_phone_number("Sir Lancelot");
    if (sir_lancelot != NULL) {
        printf("Sir Lancelot's phone number is %s\n", sir_lancelot->number);
    } else {
        printf("Sir Lancelot's phone number is not found.\n");
    }

    // Print all the phone numbers in the phone book
    print_phone_book();

    return 0; // Program completed successfully
}