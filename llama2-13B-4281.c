//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define PHONE_BOOK_SIZE 1000
#define PHONE_NUMBER_LENGTH 10
#define NAME_LENGTH 20

// Structure to store phone book entries
typedef struct {
    char name[NAME_LENGTH];
    char phone_number[PHONE_NUMBER_LENGTH];
} phone_book_entry;

// Function to generate random phone book entries
phone_book_entry generate_entry(void) {
    char name[NAME_LENGTH];
    char phone_number[PHONE_NUMBER_LENGTH];
    int i;

    // Generate a random name
    for (i = 0; i < NAME_LENGTH; i++) {
        name[i] = 'a' + (rand() % 26);
    }

    // Generate a random phone number
    for (i = 0; i < PHONE_NUMBER_LENGTH; i++) {
        phone_number[i] = '0' + (rand() % 10);
    }

    return (phone_book_entry) {
        .name = name,
        .phone_number = phone_number
    };
}

// Function to print the phone book
void print_phone_book(phone_book_entry *phone_book, int size) {
    int i;

    printf("Phone Book:\n");
    for (i = 0; i < size; i++) {
        printf("Name: %s\nPhone Number: %s\n", phone_book[i].name, phone_book[i].phone_number);
    }
}

int main(void) {
    // Create an empty phone book
    phone_book_entry phone_book[PHONE_BOOK_SIZE];

    // Generate some random phone book entries
    int i;
    for (i = 0; i < PHONE_BOOK_SIZE; i++) {
        phone_book[i] = generate_entry();
    }

    // Print the phone book
    print_phone_book(phone_book, PHONE_BOOK_SIZE);

    return 0;
}