//GEMINI-pro DATASET v1.0 Category: Browser Plugin ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <time.h>

// Don't take life seriously, it's a mere sitcom!
// This program is designed to make you laugh,
// even if it makes no sense at all.

// A struct to store the absurdity of life
typedef struct {
    char *name;
    int age;
    float height;
    double weight;
    long int iq;
} funny_person;

// A function to generate a random funny person
funny_person generate_funny_person() {
    // Seed the random number generator
    srand(time(NULL));

    // Create a new funny person
    funny_person person;

    // Give them a random name
    char *names[] = {"Bob", "Alice", "Fred", "Wilma", "Barney", "Betty", "Pebbles", "Bamm-Bamm"};
    person.name = names[rand() % 8];

    // Give them a random age
    person.age = rand() % 100;

    // Give them a random height
    person.height = (float) (rand() % 100) / 10;

    // Give them a random weight
    person.weight = (double) (rand() % 100) / 10;

    // Give them a random IQ
    person.iq = (long int) (rand() % 1000);

    // Return the funny person
    return person;
}

// A function to print a funny person
void print_funny_person(funny_person person) {
    printf("Name: %s\n", person.name);
    printf("Age: %d\n", person.age);
    printf("Height: %f\n", person.height);
    printf("Weight: %f\n", person.weight);
    printf("IQ: %ld\n", person.iq);
}

// The main function
int main() {
    // Generate a random funny person
    funny_person person = generate_funny_person();

    // Print the funny person
    print_funny_person(person);

    return 0;
}