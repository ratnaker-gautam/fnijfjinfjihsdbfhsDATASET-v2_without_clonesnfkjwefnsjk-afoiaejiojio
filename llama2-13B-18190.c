//LLAMA2-13B DATASET v1.0 Category: Game ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_LENGTH 1024
#define MAX_NUMBER 100000

// Define a structure to represent a person
typedef struct {
    char name[50];
    int age;
    double height;
} person;

// Function to generate a random person
person generate_person() {
    person p;
    int i;

    // Generate a random name
    for (i = 0; i < 50; i++) {
        p.name[i] = 'a' + (rand() % 26);
    }

    // Generate a random age
    p.age = rand() % 100 + 1;

    // Generate a random height
    p.height = (double)rand() / RAND_MAX * 100.0 + 1.5;

    return p;
}

// Function to print a person
void print_person(person p) {
    printf("Name: %s\nAge: %d\nHeight: %f\n", p.name, p.age, p.height);
}

int main() {
    // Create an array of people
    person people[10];

    // Generate 10 random people and store them in the array
    for (int i = 0; i < 10; i++) {
        people[i] = generate_person();
    }

    // Print each person in the array
    for (int i = 0; i < 10; i++) {
        print_person(people[i]);
    }

    return 0;
}