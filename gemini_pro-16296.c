//GEMINI-pro DATASET v1.0 Category: Fitness Tracker ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STEPS 10000
#define MAX_HEARTRATE 220

typedef struct {
    int steps;
    int heartrate;
    char *activity;
} FitnessData;

FitnessData *fitness_data_new() {
    FitnessData *data = malloc(sizeof(FitnessData));
    if (data == NULL) {
        return NULL;
    }
    data->steps = 0;
    data->heartrate = 0;
    data->activity = NULL;
    return data;
}

void fitness_data_free(FitnessData *data) {
    if (data == NULL) {
        return;
    }
    free(data->activity);
    free(data);
}

int fitness_data_set_steps(FitnessData *data, int steps) {
    if (data == NULL) {
        return -1;
    }
    if (steps < 0 || steps > MAX_STEPS) {
        return -2;
    }
    data->steps = steps;
    return 0;
}

int fitness_data_set_heartrate(FitnessData *data, int heartrate) {
    if (data == NULL) {
        return -1;
    }
    if (heartrate < 0 || heartrate > MAX_HEARTRATE) {
        return -2;
    }
    data->heartrate = heartrate;
    return 0;
}

int fitness_data_set_activity(FitnessData *data, char *activity) {
    if (data == NULL) {
        return -1;
    }
    if (activity == NULL) {
        return -2;
    }
    free(data->activity);
    data->activity = strdup(activity);
    return 0;
}

int fitness_data_print(FitnessData *data) {
    if (data == NULL) {
        return -1;
    }
    printf("Steps: %d\n", data->steps);
    printf("Heartrate: %d\n", data->heartrate);
    printf("Activity: %s\n", data->activity);
    return 0;
}

int main() {
    FitnessData *data = fitness_data_new();
    if (data == NULL) {
        return -1;
    }
    fitness_data_set_steps(data, 1000);
    fitness_data_set_heartrate(data, 120);
    fitness_data_set_activity(data, "Walking");
    fitness_data_print(data);
    fitness_data_free(data);
    return 0;
}