//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NAME_LENGTH 256
#define MAX_PHONE_NUMBER_LENGTH 32

// Define a struct to hold a person's name and phone number
typedef struct {
    char name[MAX_NAME_LENGTH];
    char phone_number[MAX_PHONE_NUMBER_LENGTH];
} person_t;

// Define an array to store all the people in the phone book
person_t phone_book[100];

// Function to add a person to the phone book
void add_person(person_t *person) {
    int i = 0;
    while (i < 100 && strlen(phone_book[i].name) < strlen(person->name)) {
        i++;
    }
    strcpy(phone_book[i].name, person->name);
    strcpy(phone_book[i].phone_number, person->phone_number);
}

// Function to search the phone book for a specific name
person_t *search_person(char *name) {
    int i = 0;
    while (i < 100 && strcmp(phone_book[i].name, name) != 0) {
        i++;
    }
    return (i < 100) ? &phone_book[i] : NULL;
}

// Function to print out the phone book
void print_phone_book() {
    int i = 0;
    while (i < 100) {
        printf("%s %s\n", phone_book[i].name, phone_book[i].phone_number);
        i++;
    }
}

int main() {
    // Add some people to the phone book
    person_t person1 = {"John", "555-1234"};
    person_t person2 = {"Jane", "555-5678"};
    person_t person3 = {"Bob", "555-9012"};
    add_person(&person1);
    add_person(&person2);
    add_person(&person3);

    // Search the phone book for a specific name
    person_t *found_person = search_person("Jane");
    if (found_person != NULL) {
        printf("Found %s at %s\n", found_person->name, found_person->phone_number);
    } else {
        printf("No such person in the phone book\n");
    }

    // Print out the phone book
    print_phone_book();

    return 0;
}