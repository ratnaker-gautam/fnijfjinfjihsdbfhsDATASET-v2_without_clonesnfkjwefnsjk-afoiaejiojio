//GEMINI-pro DATASET v1.0 Category: Fitness Tracker ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define the maximum number of activities that can be tracked
#define MAX_ACTIVITIES 10

// Define the structure of an activity
typedef struct {
    char *name;
    int duration;
    int intensity;
} activity_t;

// Define the structure of a fitness tracker
typedef struct {
    activity_t activities[MAX_ACTIVITIES];
    int num_activities;
} fitness_tracker_t;

// Create a new fitness tracker
fitness_tracker_t *fitness_tracker_new() {
    fitness_tracker_t *tracker = malloc(sizeof(fitness_tracker_t));
    if (tracker == NULL) {
        return NULL;
    }

    tracker->num_activities = 0;

    return tracker;
}

// Add an activity to a fitness tracker
int fitness_tracker_add_activity(fitness_tracker_t *tracker, activity_t activity) {
    if (tracker->num_activities >= MAX_ACTIVITIES) {
        return -1;
    }

    tracker->activities[tracker->num_activities++] = activity;

    return 0;
}

// Print the activities in a fitness tracker
void fitness_tracker_print(fitness_tracker_t *tracker) {
    for (int i = 0; i < tracker->num_activities; i++) {
        activity_t activity = tracker->activities[i];
        printf("%s: %d minutes, %d intensity\n", activity.name, activity.duration, activity.intensity);
    }
}

// Free the memory used by a fitness tracker
void fitness_tracker_free(fitness_tracker_t *tracker) {
    for (int i = 0; i < tracker->num_activities; i++) {
        free(tracker->activities[i].name);
    }

    free(tracker);
}

// Main function
int main() {
    // Create a new fitness tracker
    fitness_tracker_t *tracker = fitness_tracker_new();
    if (tracker == NULL) {
        fprintf(stderr, "Error: could not create fitness tracker\n");
        return EXIT_FAILURE;
    }

    // Add some activities to the fitness tracker
    activity_t activities[] = {
        {"Running", 30, 7},
        {"Cycling", 45, 8},
        {"Swimming", 20, 6},
        {"Weightlifting", 60, 9},
        {"Yoga", 30, 5},
    };

    for (int i = 0; i < 5; i++) {
        if (fitness_tracker_add_activity(tracker, activities[i]) != 0) {
            fprintf(stderr, "Error: could not add activity to fitness tracker\n");
            fitness_tracker_free(tracker);
            return EXIT_FAILURE;
        }
    }

    // Print the activities in the fitness tracker
    fitness_tracker_print(tracker);

    // Free the memory used by the fitness tracker
    fitness_tracker_free(tracker);

    return EXIT_SUCCESS;
}