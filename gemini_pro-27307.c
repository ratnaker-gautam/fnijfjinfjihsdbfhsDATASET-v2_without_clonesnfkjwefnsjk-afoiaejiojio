//GEMINI-pro DATASET v1.0 Category: Fitness Tracker ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

typedef struct {
    char *name;
    int age;
    int height;
    int weight;
    int steps;
    int calories;
} fitness_tracker;

void print_fitness_tracker(fitness_tracker *tracker) {
    printf("Name: %s\n", tracker->name);
    printf("Age: %d\n", tracker->age);
    printf("Height: %d\n", tracker->height);
    printf("Weight: %d\n", tracker->weight);
    printf("Steps: %d\n", tracker->steps);
    printf("Calories: %d\n", tracker->calories);
}

void add_steps(fitness_tracker *tracker, int steps) {
    tracker->steps += steps;
}

void add_calories(fitness_tracker *tracker, int calories) {
    tracker->calories += calories;
}

int main() {
    fitness_tracker tracker;
    tracker.name = "John Doe";
    tracker.age = 30;
    tracker.height = 180;
    tracker.weight = 75;
    tracker.steps = 0;
    tracker.calories = 0;

    print_fitness_tracker(&tracker);

    add_steps(&tracker, 10000);
    add_calories(&tracker, 500);

    printf("\n");

    print_fitness_tracker(&tracker);

    return 0;
}