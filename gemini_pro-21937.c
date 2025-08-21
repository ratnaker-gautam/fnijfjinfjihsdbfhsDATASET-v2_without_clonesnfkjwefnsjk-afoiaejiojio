//GEMINI-pro DATASET v1.0 Category: Fitness Tracker ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_STEPS 10000
#define MAX_HEART_RATE 220
#define MAX_CALORIES 5000

typedef struct fitness_tracker {
    int steps;
    int heart_rate;
    int calories;
    time_t timestamp;
} fitness_tracker;

fitness_tracker tracker;

void init_tracker() {
    tracker.steps = 0;
    tracker.heart_rate = 0;
    tracker.calories = 0;
    tracker.timestamp = time(NULL);
}

void update_tracker(int steps, int heart_rate, int calories) {
    tracker.steps += steps;
    tracker.heart_rate = heart_rate;
    tracker.calories += calories;
    tracker.timestamp = time(NULL);
}

void print_tracker() {
    printf("Steps: %d\n", tracker.steps);
    printf("Heart rate: %d bpm\n", tracker.heart_rate);
    printf("Calories: %d kcal\n", tracker.calories);
    printf("Timestamp: %s\n", ctime(&tracker.timestamp));
}

int main() {
    init_tracker();

    // Simulate some fitness activity
    srand(time(NULL));
    for (int i = 0; i < 100; i++) {
        int steps = rand() % MAX_STEPS;
        int heart_rate = rand() % MAX_HEART_RATE;
        int calories = rand() % MAX_CALORIES;
        update_tracker(steps, heart_rate, calories);
    }

    // Print the fitness tracker data
    print_tracker();

    return 0;
}