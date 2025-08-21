//LLAMA2-13B DATASET v1.0 Category: Networking ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define a struct to represent a person
struct person {
    char *name;
    int age;
    int height;
};

// Function to print a message when a person is born
void print_birthday_message(struct person *person) {
    printf("Happy birthday, %s! You are now %d years old and %d tall.\n", person->name, person->age, person->height);
}

// Function to print a message when a person grows taller
void print_growth_message(struct person *person) {
    printf("Wow, %s has grown taller! They are now %d tall.\n", person->name, person->height);
}

// Function to print a message when a person's age increases
void print_age_message(struct person *person) {
    printf("Happy birthday again, %s! You are now %d years old.\n", person->name, person->age);
}

int main() {
    // Create a person struct
    struct person person = {
        .name = "Alice",
        .age = 25,
        .height = 170
    };

    // Print birthday message
    print_birthday_message(&person);

    // Increment age and height
    person.age++;
    person.height++;

    // Print growth message
    print_growth_message(&person);

    // Increment age again
    person.age++;

    // Print age message
    print_age_message(&person);

    return 0;
}