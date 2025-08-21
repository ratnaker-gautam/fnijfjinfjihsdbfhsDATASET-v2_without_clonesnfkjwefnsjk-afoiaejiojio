//Falcon2-11B DATASET v1.0 Category: Fitness Tracker ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int age;
    double height;
    int weight;
    int steps;
    int calories;
} fitness_tracker_t;

fitness_tracker_t* create_fitness_tracker() {
    fitness_tracker_t* tracker = malloc(sizeof(fitness_tracker_t));
    if (tracker == NULL) {
        printf("Memory allocation failed\n");
        return NULL;
    }
    tracker->age = 30;
    tracker->height = 1.75;
    tracker->weight = 70;
    tracker->steps = 0;
    tracker->calories = 0;
    return tracker;
}

void destroy_fitness_tracker(fitness_tracker_t* tracker) {
    if (tracker!= NULL) {
        free(tracker);
    }
}

void update_steps(fitness_tracker_t* tracker, int steps) {
    tracker->steps += steps;
    tracker->calories += steps * 0.005;
}

void update_weight(fitness_tracker_t* tracker, int weight) {
    tracker->weight += weight;
    tracker->calories += weight * 0.0001;
}

void print_tracker(fitness_tracker_t* tracker) {
    printf("Age: %d\n", tracker->age);
    printf("Height: %f\n", tracker->height);
    printf("Weight: %d\n", tracker->weight);
    printf("Steps: %d\n", tracker->steps);
    printf("Calories: %d\n", tracker->calories);
}

int main() {
    srand(time(NULL));

    fitness_tracker_t* tracker = create_fitness_tracker();
    if (tracker!= NULL) {
        update_steps(tracker, rand() % 1000);
        update_weight(tracker, rand() % 5);
        print_tracker(tracker);
    }

    destroy_fitness_tracker(tracker);

    return 0;
}