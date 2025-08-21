//GEMINI-pro DATASET v1.0 Category: Fitness Tracker ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int steps;
    int distance;
    int calories;
    int heart_rate;
    time_t timestamp;
} fitness_data_t;

fitness_data_t *fitness_data_new(void) {
    fitness_data_t *data = malloc(sizeof(fitness_data_t));
    if (!data)
        return NULL;
    data->steps = 0;
    data->distance = 0;
    data->calories = 0;
    data->heart_rate = 0;
    data->timestamp = time(NULL);
    return data;
}

void fitness_data_free(fitness_data_t *data) {
    if (!data)
        return;
    free(data);
}

void fitness_data_print(const fitness_data_t *data) {
    if (!data)
        return;
    printf("Steps: %d\n", data->steps);
    printf("Distance: %d\n", data->distance);
    printf("Calories: %d\n", data->calories);
    printf("Heart rate: %d\n", data->heart_rate);
    printf("Timestamp: %s\n", ctime(&data->timestamp));
}

int main(void) {
    fitness_data_t *data = fitness_data_new();
    if (!data) {
        fprintf(stderr, "Error: unable to allocate memory for fitness data\n");
        return EXIT_FAILURE;
    }

    // Simulate some fitness data
    data->steps = rand() % 10000;
    data->distance = rand() % 1000;
    data->calories = rand() % 1000;
    data->heart_rate = rand() % 150;

    // Print the fitness data
    fitness_data_print(data);

    // Free the fitness data
    fitness_data_free(data);

    return EXIT_SUCCESS;
}