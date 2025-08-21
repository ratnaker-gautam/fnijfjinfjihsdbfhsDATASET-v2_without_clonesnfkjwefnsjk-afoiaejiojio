//GEMINI-pro DATASET v1.0 Category: Fitness Tracker ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_STEPS 100000
#define MAX_HEART_RATE 220

typedef struct {
    int steps;
    int heart_rate;
    time_t timestamp;
} fitness_data;

fitness_data *fitness_data_new() {
    fitness_data *data = malloc(sizeof(fitness_data));
    if (data == NULL) {
        return NULL;
    }
    data->steps = 0;
    data->heart_rate = 0;
    data->timestamp = time(NULL);
    return data;
}

void fitness_data_free(fitness_data *data) {
    free(data);
}

int fitness_data_add_steps(fitness_data *data, int steps) {
    if (data == NULL) {
        return -1;
    }
    if (steps < 0) {
        return -1;
    }
    data->steps += steps;
    if (data->steps > MAX_STEPS) {
        data->steps = MAX_STEPS;
    }
    return 0;
}

int fitness_data_add_heart_rate(fitness_data *data, int heart_rate) {
    if (data == NULL) {
        return -1;
    }
    if (heart_rate < 0) {
        return -1;
    }
    data->heart_rate += heart_rate;
    if (data->heart_rate > MAX_HEART_RATE) {
        data->heart_rate = MAX_HEART_RATE;
    }
    return 0;
}

int fitness_data_get_steps(fitness_data *data) {
    if (data == NULL) {
        return -1;
    }
    return data->steps;
}

int fitness_data_get_heart_rate(fitness_data *data) {
    if (data == NULL) {
        return -1;
    }
    return data->heart_rate;
}

time_t fitness_data_get_timestamp(fitness_data *data) {
    if (data == NULL) {
        return -1;
    }
    return data->timestamp;
}

int main() {
    fitness_data *data = fitness_data_new();
    if (data == NULL) {
        return -1;
    }

    // Simulate some fitness data
    for (int i = 0; i < 100; i++) {
        fitness_data_add_steps(data, rand() % 1000);
        fitness_data_add_heart_rate(data, rand() % 50);
    }

    // Print the fitness data
    printf("Steps: %d\n", fitness_data_get_steps(data));
    printf("Heart rate: %d\n", fitness_data_get_heart_rate(data));
    printf("Timestamp: %ld\n", fitness_data_get_timestamp(data));

    // Free the fitness data
    fitness_data_free(data);

    return 0;
}