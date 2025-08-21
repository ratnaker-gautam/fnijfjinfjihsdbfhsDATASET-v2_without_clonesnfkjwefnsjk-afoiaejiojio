//GEMINI-pro DATASET v1.0 Category: Fitness Tracker ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the states of the fitness tracker
#define STATE_IDLE 0
#define STATE_WALKING 1
#define STATE_RUNNING 2
#define STATE_CYCLING 3

// Define the possible activities
#define ACTIVITY_NONE 0
#define ACTIVITY_WALKING 1
#define ACTIVITY_RUNNING 2
#define ACTIVITY_CYCLING 3

// Define the data structure for the fitness tracker
typedef struct {
    int state;
    int activity;
    int steps;
    int distance;
    int calories;
    time_t start_time;
    time_t end_time;
} fitness_tracker_t;

// Initialize the fitness tracker
void fitness_tracker_init(fitness_tracker_t *tracker) {
    tracker->state = STATE_IDLE;
    tracker->activity = ACTIVITY_NONE;
    tracker->steps = 0;
    tracker->distance = 0;
    tracker->calories = 0;
    tracker->start_time = 0;
    tracker->end_time = 0;
}

// Start a new activity
void fitness_tracker_start_activity(fitness_tracker_t *tracker, int activity) {
    tracker->state = STATE_WALKING;
    tracker->activity = activity;
    tracker->start_time = time(NULL);
}

// Stop the current activity
void fitness_tracker_stop_activity(fitness_tracker_t *tracker) {
    tracker->state = STATE_IDLE;
    tracker->end_time = time(NULL);
}

// Get the total number of steps taken
int fitness_tracker_get_steps(fitness_tracker_t *tracker) {
    return tracker->steps;
}

// Get the total distance traveled
int fitness_tracker_get_distance(fitness_tracker_t *tracker) {
    return tracker->distance;
}

// Get the total number of calories burned
int fitness_tracker_get_calories(fitness_tracker_t *tracker) {
    return tracker->calories;
}

// Get the start time of the current activity
time_t fitness_tracker_get_start_time(fitness_tracker_t *tracker) {
    return tracker->start_time;
}

// Get the end time of the current activity
time_t fitness_tracker_get_end_time(fitness_tracker_t *tracker) {
    return tracker->end_time;
}

// Print the fitness tracker data
void fitness_tracker_print(fitness_tracker_t *tracker) {
    printf("State: %d\n", tracker->state);
    printf("Activity: %d\n", tracker->activity);
    printf("Steps: %d\n", tracker->steps);
    printf("Distance: %d\n", tracker->distance);
    printf("Calories: %d\n", tracker->calories);
    printf("Start time: %s", ctime(&tracker->start_time));
    printf("End time: %s", ctime(&tracker->end_time));
}

// Main function
int main() {
    // Create a new fitness tracker
    fitness_tracker_t tracker;
    fitness_tracker_init(&tracker);

    // Start a walking activity
    fitness_tracker_start_activity(&tracker, ACTIVITY_WALKING);

    // Simulate walking for 30 minutes
    sleep(30 * 60);

    // Stop the walking activity
    fitness_tracker_stop_activity(&tracker);

    // Print the fitness tracker data
    fitness_tracker_print(&tracker);

    return 0;
}