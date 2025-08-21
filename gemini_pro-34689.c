//GEMINI-pro DATASET v1.0 Category: Fitness Tracker ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_STEPS 100000
#define MAX_HEART_RATE 220
#define MAX_CALORIES 5000

struct fitness_tracker {
    int steps;
    int heart_rate;
    int calories;
    time_t timestamp;
};

struct fitness_tracker *new_fitness_tracker(void) {
    struct fitness_tracker *tracker = malloc(sizeof(struct fitness_tracker));
    if (tracker == NULL) {
        return NULL;
    }
    tracker->steps = 0;
    tracker->heart_rate = 0;
    tracker->calories = 0;
    tracker->timestamp = time(NULL);
    return tracker;
}

void free_fitness_tracker(struct fitness_tracker *tracker) {
    free(tracker);
}

int add_steps(struct fitness_tracker *tracker, int steps) {
    if (steps < 0 || steps > MAX_STEPS) {
        return -1;
    }
    tracker->steps += steps;
    return 0;
}

int add_heart_rate(struct fitness_tracker *tracker, int heart_rate) {
    if (heart_rate < 0 || heart_rate > MAX_HEART_RATE) {
        return -1;
    }
    tracker->heart_rate += heart_rate;
    return 0;
}

int add_calories(struct fitness_tracker *tracker, int calories) {
    if (calories < 0 || calories > MAX_CALORIES) {
        return -1;
    }
    tracker->calories += calories;
    return 0;
}

void print_fitness_tracker(struct fitness_tracker *tracker) {
    printf("Steps: %d\n", tracker->steps);
    printf("Heart rate: %d\n", tracker->heart_rate);
    printf("Calories: %d\n", tracker->calories);
    printf("Timestamp: %s\n", ctime(&tracker->timestamp));
}

int main(void) {
    struct fitness_tracker *tracker = new_fitness_tracker();
    if (tracker == NULL) {
        return -1;
    }

    add_steps(tracker, 1000);
    add_heart_rate(tracker, 120);
    add_calories(tracker, 200);

    print_fitness_tracker(tracker);

    free_fitness_tracker(tracker);

    return 0;
}