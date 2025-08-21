//GEMINI-pro DATASET v1.0 Category: Fitness Tracker ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <math.h>

typedef struct {
    int32_t steps;
    float distance;
    int32_t calories;
    int32_t heart_rate;
} fitness_data_t;

typedef struct {
    fitness_data_t data[1000];
    size_t count;
} fitness_tracker_t;

static fitness_tracker_t fitness_tracker;

static void fitness_tracker_init(void)
{
    fitness_tracker.count = 0;
}

static void fitness_tracker_add_data(const fitness_data_t *data)
{
    if (fitness_tracker.count >= 1000) {
        return;
    }

    fitness_tracker.data[fitness_tracker.count++] = *data;
}

static void fitness_tracker_print_summary(void)
{
    int32_t total_steps = 0;
    float total_distance = 0.0f;
    int32_t total_calories = 0;
    int32_t min_heart_rate = 2147483647;
    int32_t max_heart_rate = -2147483648;

    for (size_t i = 0; i < fitness_tracker.count; i++) {
        total_steps += fitness_tracker.data[i].steps;
        total_distance += fitness_tracker.data[i].distance;
        total_calories += fitness_tracker.data[i].calories;

        if (fitness_tracker.data[i].heart_rate < min_heart_rate) {
            min_heart_rate = fitness_tracker.data[i].heart_rate;
        }

        if (fitness_tracker.data[i].heart_rate > max_heart_rate) {
            max_heart_rate = fitness_tracker.data[i].heart_rate;
        }
    }

    printf("Total steps: %d\n", total_steps);
    printf("Total distance: %.2f km\n", total_distance / 1000.0f);
    printf("Total calories: %d\n", total_calories);
    printf("Minimum heart rate: %d bpm\n", min_heart_rate);
    printf("Maximum heart rate: %d bpm\n", max_heart_rate);
}

int main(void)
{
    fitness_tracker_init();

    fitness_data_t data = {
        .steps = 1000,
        .distance = 1.0f,
        .calories = 100,
        .heart_rate = 80
    };

    fitness_tracker_add_data(&data);

    data = (fitness_data_t) {
        .steps = 2000,
        .distance = 2.0f,
        .calories = 200,
        .heart_rate = 90
    };

    fitness_tracker_add_data(&data);

    data = (fitness_data_t) {
        .steps = 3000,
        .distance = 3.0f,
        .calories = 300,
        .heart_rate = 100
    };

    fitness_tracker_add_data(&data);

    fitness_tracker_print_summary();

    return 0;
}