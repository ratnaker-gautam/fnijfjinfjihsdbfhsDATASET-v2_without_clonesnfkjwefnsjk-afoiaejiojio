//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_NAME_LENGTH 256
#define MAX_PHONE_NUMBER_LENGTH 20

// Define a struct to hold a person's name and phone number
typedef struct {
    char name[MAX_NAME_LENGTH];
    char phone_number[MAX_PHONE_NUMBER_LENGTH];
} person_t;

// Function to read a person's name and phone number from the user
void get_name_and_phone_number(person_t *person) {
    printf("Enter your name: ");
    fgets(person->name, MAX_NAME_LENGTH, stdin);
    person->name[strcspn(person->name, "\n")] = 0; // Remove the newline character

    printf("Enter your phone number: ");
    fgets(person->phone_number, MAX_PHONE_NUMBER_LENGTH, stdin);
    person->phone_number[strcspn(person->phone_number, "\n")] = 0; // Remove the newline character
}

// Function to print a person's name and phone number
void print_name_and_phone_number(const person_t *person) {
    printf("Name: %s\nPhone Number: %s\n", person->name, person->phone_number);
}

int main() {
    // Create an array to store the person's name and phone number
    person_t person;

    // Set the current time and date
    time_t now = time(NULL);
    struct tm *current_time = localtime(&now);
    char current_time_string[50];
    strftime(current_time_string, sizeof(current_time_string), "%I:%M %p", current_time);

    // Get the person's name and phone number
    get_name_and_phone_number(&person);

    // Print the person's name and phone number, along with the current time
    print_name_and_phone_number(&person);
    printf("It is currently %s\n", current_time_string);

    return 0;
}