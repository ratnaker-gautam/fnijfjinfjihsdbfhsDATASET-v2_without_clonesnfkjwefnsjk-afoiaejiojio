//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NAME_LENGTH 50
#define MAX_PHONE_NUMBER_LENGTH 20

// Define a struct to hold a person's name and phone number
struct person {
    char name[MAX_NAME_LENGTH];
    char phone_number[MAX_PHONE_NUMBER_LENGTH];
};

// Define a function to read a person's name and phone number from the user
void read_person(struct person *person) {
    printf("Enter your name: ");
    fgets(person->name, MAX_NAME_LENGTH, stdin);
    printf("Enter your phone number: ");
    fgets(person->phone_number, MAX_PHONE_NUMBER_LENGTH, stdin);
}

// Define a function to print a list of people's names and phone numbers
void print_people(struct person *people, int count) {
    int i;
    for (i = 0; i < count; i++) {
        printf("%s's phone number is %s\n", people[i].name, people[i].phone_number);
    }
}

// Define a function to find a person by name
struct person *find_person(struct person *people, int count, char *name) {
    int i;
    for (i = 0; i < count; i++) {
        if (strcmp(people[i].name, name) == 0) {
            return &people[i];
        }
    }
    return NULL;
}

int main() {
    // Create an array of structs to hold the people's information
    struct person people[10];
    int count = 0;

    // Read the people's information until the user enters "Exit"
    while (1) {
        // Read a person's name and phone number
        read_person(&people[count]);

        // Check if the user wants to add another person
        printf("Do you want to add another person? (Y/N): ");
        char answer = getchar();
        if (answer == 'N') {
            break;
        }

        // Increment the count of people
        count++;
    }

    // Print the list of people's names and phone numbers
    print_people(people, count);

    // Find a person by name
    char name[] = "John";
    struct person *john = find_person(people, count, name);
    if (john != NULL) {
        printf("John's phone number is %s\n", john->phone_number);
    } else {
        printf("Sorry, I couldn't find John in the list.\n");
    }

    return 0;
}