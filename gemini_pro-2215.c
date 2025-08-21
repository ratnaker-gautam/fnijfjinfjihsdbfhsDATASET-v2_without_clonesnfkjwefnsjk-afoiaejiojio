//GEMINI-pro DATASET v1.0 Category: Fitness Tracker ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct fitness_tracker {
    char *name;
    int age;
    int weight;
    int height;
    int steps;
    int calories;
    int distance;
    int active_minutes;
    int sleep_hours;
};

void print_fitness_tracker(struct fitness_tracker *tracker) {
    printf("Name: %s\n", tracker->name);
    printf("Age: %d\n", tracker->age);
    printf("Weight: %d\n", tracker->weight);
    printf("Height: %d\n", tracker->height);
    printf("Steps: %d\n", tracker->steps);
    printf("Calories: %d\n", tracker->calories);
    printf("Distance: %d\n", tracker->distance);
    printf("Active minutes: %d\n", tracker->active_minutes);
    printf("Sleep hours: %d\n", tracker->sleep_hours);
}

int main() {
    struct fitness_tracker romeo = {
        .name = "Romeo",
        .age = 16,
        .weight = 65,
        .height = 170,
        .steps = 10000,
        .calories = 2500,
        .distance = 5,
        .active_minutes = 60,
        .sleep_hours = 8
    };

    struct fitness_tracker juliet = {
        .name = "Juliet",
        .age = 14,
        .weight = 50,
        .height = 160,
        .steps = 8000,
        .calories = 2000,
        .distance = 4,
        .active_minutes = 45,
        .sleep_hours = 7
    };

    printf("Romeo and Juliet's Fitness Tracker\n");
    printf("---------------------------------\n");
    print_fitness_tracker(&romeo);
    printf("\n");
    print_fitness_tracker(&juliet);

    return 0;
}