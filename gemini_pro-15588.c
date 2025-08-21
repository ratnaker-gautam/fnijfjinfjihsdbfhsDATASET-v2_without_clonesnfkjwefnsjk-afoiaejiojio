//GEMINI-pro DATASET v1.0 Category: Time Travel Simulator ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the number of years in the simulation
#define NUM_YEARS 100

// Define the minimum and maximum age of a person
#define MIN_AGE 1
#define MAX_AGE 100

// Define the probability of a person dying in a given year
#define PROB_DEATH 0.01

// Define the probability of a person giving birth in a given year
#define PROB_BIRTH 0.02

// Define the maximum number of children a person can have
#define MAX_CHILDREN 10

// Create a struct to represent a person
typedef struct {
    int age;
    int num_children;
    int children[MAX_CHILDREN];
    int parent1;
    int parent2;
} person;

// Create an array of people
person people[1000];

// Initialize the population
void init_population() {
    // Create the first person
    people[0].age = MIN_AGE;
    people[0].num_children = 0;
    people[0].parent1 = -1;
    people[0].parent2 = -1;

    // Create the remaining people
    for (int i = 1; i < 1000; i++) {
        // Set the person's age
        people[i].age = MIN_AGE;

        // Set the person's number of children
        people[i].num_children = 0;

        // Set the person's parents
        people[i].parent1 = -1;
        people[i].parent2 = -1;
    }
}

// Simulate the passage of time
void simulate_time() {
    // Loop through each year
    for (int year = 0; year < NUM_YEARS; year++) {
        // Loop through each person
        for (int i = 0; i < 1000; i++) {
            // Increment the person's age
            people[i].age++;

            // Check if the person has died
            if (people[i].age > MAX_AGE || rand() < PROB_DEATH) {
                // Remove the person from the population
                for (int j = i; j < 999; j++) {
                    people[j] = people[j + 1];
                }
                i--;
                continue;
            }

            // Check if the person has given birth
            if (people[i].age >= 18 && rand() < PROB_BIRTH) {
                // Create a new person
                person new_person;
                new_person.age = MIN_AGE;
                new_person.num_children = 0;
                new_person.parent1 = i;
                new_person.parent2 = -1;

                // Add the new person to the population
                people[i].num_children++;
                people[i].children[people[i].num_children - 1] = 999 + i;
                people[999 + i] = new_person;
            }
        }
    }
}

// Print the population
void print_population() {
    // Loop through each person
    for (int i = 0; i < 1000; i++) {
        // Print the person's age
        printf("Person %d: age %d, children %d\n", i, people[i].age, people[i].num_children);

        // Print the person's children
        for (int j = 0; j < people[i].num_children; j++) {
            printf("  Child %d: age %d\n", people[i].children[j], people[people[i].children[j]].age);
        }
    }
}

// Main function
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Initialize the population
    init_population();

    // Simulate the passage of time
    simulate_time();

    // Print the population
    print_population();

    return 0;
}