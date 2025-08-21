//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: modular
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <assert.h>

#define MAX_NAME_LENGTH 256
#define MAX_PHONE_NUMBER_LENGTH 20

// Structure to store a person's name and phone number
typedef struct {
    char name[MAX_NAME_LENGTH];
    char phone_number[MAX_PHONE_NUMBER_LENGTH];
} person_t;

// Function to print a person's name and phone number
void print_person(person_t *person) {
    printf("Name: %s\nPhone: %s\n", person->name, person->phone_number);
}

// Function to add a new person to the phone book
void add_person(person_t *phone_book, const char *name, const char *phone_number) {
    // Check if the name is already in the phone book
    for (int i = 0; i < MAX_NAME_LENGTH; i++) {
        if (strcmp(phone_book[i].name, name) == 0) {
            // If the name is already in the phone book, update the phone number
            strcpy(phone_book[i].phone_number, phone_number);
            return;
        }
    }
    // If the name is not in the phone book, add a new entry
    person_t new_person;
    strcpy(new_person.name, name);
    strcpy(new_person.phone_number, phone_number);
    phone_book[MAX_NAME_LENGTH] = new_person;
}

// Function to search for a person in the phone book
int search_person(person_t *phone_book, const char *name) {
    for (int i = 0; i < MAX_NAME_LENGTH; i++) {
        if (strcmp(phone_book[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

// Function to remove a person from the phone book
void remove_person(person_t *phone_book, int index) {
    if (index < MAX_NAME_LENGTH) {
        memset(&phone_book[index], 0, sizeof(person_t));
    }
}

int main() {
    // Initialize the phone book
    person_t phone_book[MAX_NAME_LENGTH];
    for (int i = 0; i < MAX_NAME_LENGTH; i++) {
        strcpy(phone_book[i].name, "Nobody");
        strcpy(phone_book[i].phone_number, "N/A");
    }

    // Add some people to the phone book
    add_person(phone_book, "John Doe", "555-1234");
    add_person(phone_book, "Jane Doe", "555-5678");
    add_person(phone_book, "Bob Smith", "555-9012");

    // Search for a person in the phone book
    int index = search_person(phone_book, "Jane Doe");
    if (index != -1) {
        print_person(&phone_book[index]);
    } else {
        printf("Person not found\n");
    }

    // Remove a person from the phone book
    remove_person(phone_book, 1);

    return 0;
}