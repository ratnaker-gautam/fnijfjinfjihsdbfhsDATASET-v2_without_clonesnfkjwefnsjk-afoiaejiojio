//GEMINI-pro DATASET v1.0 Category: Fitness Tracker ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

struct person {
    char name[30];
    int age;
    double height;
    double weight;
};

struct fitness_tracker {
    struct person person;
    int steps_taken;
    int calories_burned;
    int distance_traveled;
};

void print_person(struct person person) {
    printf("Name: %s\n", person.name);
    printf("Age: %d\n", person.age);
    printf("Height: %.2f cm\n", person.height);
    printf("Weight: %.2f kg\n", person.weight);
}

void print_fitness_tracker(struct fitness_tracker fitness_tracker) {
    print_person(fitness_tracker.person);
    printf("Steps taken: %d\n", fitness_tracker.steps_taken);
    printf("Calories burned: %d\n", fitness_tracker.calories_burned);
    printf("Distance traveled: %.2f km\n", fitness_tracker.distance_traveled);
}

void update_fitness_tracker(struct fitness_tracker *fitness_tracker, int steps_taken, int calories_burned, double distance_traveled) {
    fitness_tracker->steps_taken += steps_taken;
    fitness_tracker->calories_burned += calories_burned;
    fitness_tracker->distance_traveled += distance_traveled;
}

int main() {
    struct fitness_tracker fitness_tracker = {
        {"John Doe", 30, 180.0, 80.0},
        0,
        0,
        0.0
    };

    update_fitness_tracker(&fitness_tracker, 10000, 500, 5.0);

    print_fitness_tracker(fitness_tracker);

    return 0;
}