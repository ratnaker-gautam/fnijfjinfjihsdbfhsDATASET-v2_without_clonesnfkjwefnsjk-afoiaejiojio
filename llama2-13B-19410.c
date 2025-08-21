//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NAME_LENGTH 50
#define MAX_PHONE_NUMBER_LENGTH 20

// Structure to hold a person's name and phone number
typedef struct {
    char name[MAX_NAME_LENGTH];
    char phone_number[MAX_PHONE_NUMBER_LENGTH];
} person;

// Function to print a surprised message
void surprise(void) {
    printf("O_O WHOA! Did you really just do that?! \n");
}

// Function to get a person's name and phone number
void get_name_and_phone_number(person *person) {
    printf("What's your name? ");
    fgets(person->name, MAX_NAME_LENGTH, stdin);
    printf("What's your phone number? ");
    fgets(person->phone_number, MAX_PHONE_NUMBER_LENGTH, stdin);
}

// Function to print the phone book
void print_phone_book(person *phone_book, int num_people) {
    for (int i = 0; i < num_people; i++) {
        printf("%d. %s %s\n", i + 1, phone_book[i].name, phone_book[i].phone_number);
    }
}

int main() {
    // Create an array of people
    person phone_book[10];

    // Initialize the array with some random names and phone numbers
    for (int i = 0; i < 10; i++) {
        get_name_and_phone_number(&phone_book[i]);
    }

    // Print the phone book
    print_phone_book(phone_book, 10);

    // Surprise the user with a random message
    surprise();

    return 0;
}