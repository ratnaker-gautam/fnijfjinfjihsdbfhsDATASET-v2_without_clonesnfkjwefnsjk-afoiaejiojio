//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_STEPS 10000
#define HEART_RATE_ZONE_MIN 120
#define HEART_RATE_ZONE_MAX 180

struct step {
    time_t timestamp;
    int count;
};

struct heart_rate {
    time_t timestamp;
    int bpm;
};

struct distance {
    time_t timestamp;
    double distance;
};

struct fitness_data {
    struct step steps[MAX_STEPS];
    struct heart_rate heart_rates[MAX_STEPS];
    struct distance distances[MAX_STEPS];
};

int main() {
    struct fitness_data data;
    int i, j;
    time_t current_time;

    // Initialize data
    for (i = 0; i < MAX_STEPS; i++) {
        data.steps[i].count = 0;
        data.heart_rates[i].bpm = 0;
        data.distances[i].distance = 0;
    }

    // Simulate steps
    for (i = 0; i < 10000; i++) {
        data.steps[i].count = i + 1;
        data.steps[i].timestamp = i * 60;
    }

    // Simulate heart rate
    for (i = 0; i < 10000; i++) {
        data.heart_rates[i].bpm = rand() % (HEART_RATE_ZONE_MAX - HEART_RATE_ZONE_MIN) + HEART_RATE_ZONE_MIN;
        data.heart_rates[i].timestamp = i * 60;
    }

    // Simulate distance
    for (i = 0; i < 10000; i++) {
        data.distances[i].distance = (double)i / 10.0;
        data.distances[i].timestamp = i * 60;
    }

    // Print summary
    printf("Fitness summary:\n");
    printf("Steps taken: %d\n", data.steps[MAX_STEPS - 1].count);
    printf("Average heart rate: %d bpm\n", 0);
    printf("Total distance covered: %.2f km\n", data.distances[MAX_STEPS - 1].distance);

    return 0;
}