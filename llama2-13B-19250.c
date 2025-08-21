//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

#define PHONE_BOOK_SIZE 1000
#define MAX_NAME_LENGTH 50
#define MAX_PHONE_NUMBER_LENGTH 20

// Structure to store a person's name and phone number
typedef struct {
    char name[MAX_NAME_LENGTH];
    char phone_number[MAX_PHONE_NUMBER_LENGTH];
} person_t;

// Function to add a person to the phone book
void add_person(person_t *phone_book, int size, const char *name, const char *phone_number) {
    // Check if the person already exists in the phone book
    for (int i = 0; i < size; i++) {
        if (strcmp(phone_book[i].name, name) == 0) {
            printf("Person already exists in the phone book.\n");
            return;
        }
    }

    // If the person does not exist, add them to the phone book
    if (size == PHONE_BOOK_SIZE) {
        printf("Phone book is full. Unable to add person.\n");
        return;
    }

    person_t new_person;
    strcpy(new_person.name, name);
    strcpy(new_person.phone_number, phone_number);
    phone_book[size] = new_person;
    size++;
}

// Function to search for a person in the phone book
int find_person(person_t *phone_book, int size, const char *name) {
    for (int i = 0; i < size; i++) {
        if (strcmp(phone_book[i].name, name) == 0) {
            return i;
        }
    }

    return -1;
}

int main() {
    // Initialize the phone book with 1000 slots
    person_t phone_book[PHONE_BOOK_SIZE];

    // Add some people to the phone book
    add_person(phone_book, PHONE_BOOK_SIZE, "John Doe", "555-1234");
    add_person(phone_book, PHONE_BOOK_SIZE, "Jane Doe", "555-5678");
    add_person(phone_book, PHONE_BOOK_SIZE, "Bob Smith", "555-9012");

    // Search for a person in the phone book
    int found = find_person(phone_book, PHONE_BOOK_SIZE, "Jane Doe");
    if (found != -1) {
        printf("Found Jane Doe at index %d\n", found);
    } else {
        printf("Jane Doe not found in the phone book\n");
    }

    return 0;
}