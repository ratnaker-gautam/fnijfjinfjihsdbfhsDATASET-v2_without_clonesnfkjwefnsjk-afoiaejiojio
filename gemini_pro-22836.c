//GEMINI-pro DATASET v1.0 Category: Fitness Tracker ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *name;
    int age;
    double height;
    double weight;
} person_t;

typedef struct {
    person_t person;
    int steps;
    int calories;
    int distance;
} fitness_t;

void print_person(person_t person) {
    printf("Name: %s\n", person.name);
    printf("Age: %d\n", person.age);
    printf("Height: %.2f m\n", person.height);
    printf("Weight: %.2f kg\n", person.weight);
}

void print_fitness(fitness_t fitness) {
    printf("Steps: %d\n", fitness.steps);
    printf("Calories: %d\n", fitness.calories);
    printf("Distance: %.2f km\n", fitness.distance);
}

int main() {
    fitness_t fitness = {
        .person = {
            .name = "John Doe",
            .age = 30,
            .height = 1.80,
            .weight = 80.0
        },
        .steps = 10000,
        .calories = 500,
        .distance = 5.0
    };

    print_person(fitness.person);
    printf("\n");
    print_fitness(fitness);

    return 0;
}