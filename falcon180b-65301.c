//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>

// Define the structure of a fitness tracker
typedef struct {
    int steps;
    int distance;
    int calories_burned;
    int heart_rate;
    int sleep_duration;
    int water_intake;
} fitness_tracker_t;

// Function to initialize the fitness tracker
void init_fitness_tracker(fitness_tracker_t* tracker) {
    tracker->steps = 0;
    tracker->distance = 0;
    tracker->calories_burned = 0;
    tracker->heart_rate = 0;
    tracker->sleep_duration = 0;
    tracker->water_intake = 0;
}

// Function to update the fitness tracker
void update_fitness_tracker(fitness_tracker_t* tracker, int steps, int distance, int calories_burned, int heart_rate, int sleep_duration, int water_intake) {
    tracker->steps += steps;
    tracker->distance += distance;
    tracker->calories_burned += calories_burned;
    tracker->heart_rate += heart_rate;
    tracker->sleep_duration += sleep_duration;
    tracker->water_intake += water_intake;
}

// Function to display the fitness tracker data
void display_fitness_tracker(fitness_tracker_t* tracker) {
    printf("Steps: %d\n", tracker->steps);
    printf("Distance: %d\n", tracker->distance);
    printf("Calories Burned: %d\n", tracker->calories_burned);
    printf("Heart Rate: %d\n", tracker->heart_rate);
    printf("Sleep Duration: %d\n", tracker->sleep_duration);
    printf("Water Intake: %d\n", tracker->water_intake);
}

int main() {
    // Initialize the fitness tracker
    fitness_tracker_t tracker;
    init_fitness_tracker(&tracker);

    // Update the fitness tracker
    update_fitness_tracker(&tracker, 5000, 2.5, 300, 80, 8, 2000);

    // Display the fitness tracker data
    display_fitness_tracker(&tracker);

    return 0;
}