//LLAMA2-13B DATASET v1.0 Category: Game ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NAME_LENGTH 20
#define MAX_AGE 100

// Structure to store information about a person
typedef struct {
    char name[MAX_NAME_LENGTH];
    int age;
} person;

// Function to generate a random name for a person
void generate_name(person *p) {
    int i, j;
    for (i = 0; i < MAX_NAME_LENGTH; i++) {
        p->name[i] = 'a' + (rand() % 26);
    }
}

// Function to generate a random age for a person
void generate_age(person *p) {
    int age = rand() % MAX_AGE + 1;
    p->age = age;
}

// Function to print a person's information
void print_person(person p) {
    printf("Name: %s\n", p.name);
    printf("Age: %d\n", p.age);
}

int main() {
    // Create an array of people
    person people[5];

    // Initialize the array with random names and ages
    for (int i = 0; i < 5; i++) {
        generate_name(&people[i]);
        generate_age(&people[i]);
    }

    // Print each person's information
    for (int i = 0; i < 5; i++) {
        print_person(people[i]);
    }

    return 0;
}