//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_STEPS 10000
#define MAX_DISTANCE 10000
#define MAX_CALORIES 10000

struct step {
    int count;
    double distance;
    double calories;
};

struct step steps[MAX_STEPS];
int current_step = 0;

void add_step(double distance, double calories) {
    if (current_step >= MAX_STEPS) {
        printf("Error: Maximum steps reached.\n");
        exit(1);
    }
    steps[current_step].distance = distance;
    steps[current_step].calories = calories;
    current_step++;
}

void print_steps() {
    int i;
    printf("Steps:\n");
    for (i = 0; i < current_step; i++) {
        printf("%d. Distance: %.2f meters, Calories burned: %.2f\n", i+1, steps[i].distance, steps[i].calories);
    }
}

int main() {
    double distance = 0;
    double calories = 0;
    double step_distance = 0.762; // Average step length in meters
    double calorie_factor = 0.042; // Calories burned per meter

    srand(time(NULL));

    while (1) {
        int choice = rand() % 3;
        switch (choice) {
        case 0: // Add step
            distance += step_distance;
            calories += distance * calorie_factor;
            add_step(distance, calories);
            break;
        case 1: // Remove step
            if (current_step == 0) {
                printf("No steps to remove.\n");
            } else {
                current_step--;
            }
            break;
        case 2: // Print steps
            print_steps();
            break;
        }
    }

    return 0;
}