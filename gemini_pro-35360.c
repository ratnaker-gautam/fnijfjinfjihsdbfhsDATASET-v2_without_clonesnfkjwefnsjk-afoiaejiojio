//GEMINI-pro DATASET v1.0 Category: Fitness Tracker ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <stdint.h>
#include <time.h>

#define MAX_STEPS 10000
#define MAX_HEART_RATE 220
#define MAX_SLEEP_DURATION 12

typedef struct {
    uint16_t steps;
    uint8_t heart_rate;
    uint8_t sleep_duration;
} fitness_data_t;

typedef struct {
    fitness_data_t data[MAX_STEPS];
    uint16_t data_count;
} fitness_tracker_t;

fitness_tracker_t tracker;

void fitness_tracker_init(fitness_tracker_t *tracker) {
    memset(tracker, 0, sizeof(fitness_tracker_t));
}

void fitness_tracker_add_data(fitness_tracker_t *tracker, fitness_data_t *data) {
    if (tracker->data_count < MAX_STEPS) {
        tracker->data[tracker->data_count++] = *data;
    }
}

void fitness_tracker_print_data(fitness_tracker_t *tracker) {
    printf("Fitness Data:\n");
    for (int i = 0; i < tracker->data_count; i++) {
        printf("  Steps: %d\n", tracker->data[i].steps);
        printf("  Heart Rate: %d\n", tracker->data[i].heart_rate);
        printf("  Sleep Duration: %d\n", tracker->data[i].sleep_duration);
    }
}

int main(void) {
    fitness_tracker_init(&tracker);

    // Generate some random data
    srand(time(NULL));
    for (int i = 0; i < MAX_STEPS; i++) {
        fitness_data_t data;
        data.steps = rand() % MAX_STEPS;
        data.heart_rate = rand() % MAX_HEART_RATE;
        data.sleep_duration = rand() % MAX_SLEEP_DURATION;

        fitness_tracker_add_data(&tracker, &data);
    }

    fitness_tracker_print_data(&tracker);

    return 0;
}