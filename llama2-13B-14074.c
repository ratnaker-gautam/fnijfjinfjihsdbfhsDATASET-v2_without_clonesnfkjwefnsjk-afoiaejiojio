//LLAMA2-13B DATASET v1.0 Category: Educational ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Declare a struct to represent a person
struct Person {
    char *name;
    int age;
    char gender;
};

// Declare a function to create a new person
struct Person createPerson(char *name, int age, char gender) {
    struct Person p = {name, age, gender};
    return p;
}

// Declare a function to print a person's details
void printPerson(struct Person p) {
    printf("Name: %s\nAge: %d\nGender: %c\n", p.name, p.age, p.gender);
}

// Declare a function to calculate the age difference between two people
int calculateAgeDiff(struct Person p1, struct Person p2) {
    int ageDiff = p1.age - p2.age;
    if (ageDiff < 0) {
        ageDiff = -ageDiff;
    }
    return ageDiff;
}

int main() {
    // Create two people
    struct Person person1 = createPerson("Alice", 25, 'F');
    struct Person person2 = createPerson("Bob", 30, 'M');

    // Print the people's details
    printPerson(person1);
    printPerson(person2);

    // Calculate the age difference between the two people
    int ageDiff = calculateAgeDiff(person1, person2);
    printf("Age difference: %d\n", ageDiff);

    // Print a message based on the age difference
    if (ageDiff > 5) {
        printf("Bob is older than Alice by more than 5 years.\n");
    } else if (ageDiff < -5) {
        printf("Alice is younger than Bob by more than 5 years.\n");
    } else {
        printf("Bob and Alice are the same age.\n");
    }

    return 0;
}