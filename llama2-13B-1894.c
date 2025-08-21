//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 256
#define MAX_PHONE_NUMBER_LENGTH 32

// Structure to store a person's name and phone number
typedef struct {
    char name[MAX_NAME_LENGTH];
    char phone_number[MAX_PHONE_NUMBER_LENGTH];
} person;

// Function to read a person's name and phone number from the user
void get_person_info(person *person) {
    printf("Enter your name: ");
    fgets(person->name, MAX_NAME_LENGTH, stdin);
    person->name[strcspn(person->name, "\n")] = 0; // Remove the newline character

    printf("Enter your phone number: ");
    fgets(person->phone_number, MAX_PHONE_NUMBER_LENGTH, stdin);
    person->phone_number[strcspn(person->phone_number, "\n")] = 0; // Remove the newline character
}

// Function to print the phone book
void print_phone_book(person *phone_book, int num_entries) {
    int i;
    for (i = 0; i < num_entries; i++) {
        printf("%d. %s %s\n", i + 1, phone_book[i].name, phone_book[i].phone_number);
    }
}

int main() {
    // Initialize the phone book with 10 empty slots
    person phone_book[10];
    int num_entries = 0;

    // Loop until the user decides to stop adding entries
    while (1) {
        // Ask the user for a name and phone number
        get_person_info(&phone_book[num_entries]);

        // Check if the user entered a valid name and phone number
        if (phone_book[num_entries].name[0] == 0 || phone_book[num_entries].phone_number[0] == 0) {
            printf("Invalid entry. Try again.\n");
            continue;
        }

        // Increment the number of entries
        num_entries++;

        // Check if we've reached the maximum number of entries
        if (num_entries >= 10) {
            break;
        }
    }

    // Print the phone book
    print_phone_book(phone_book, num_entries);

    return 0;
}