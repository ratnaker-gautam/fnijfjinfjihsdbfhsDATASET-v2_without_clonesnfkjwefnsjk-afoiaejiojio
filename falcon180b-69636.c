//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_WORKOUTS 100
#define MAX_SAMPLES 100

struct workout {
    char name[50];
    int duration;
    int calories;
};

struct sample {
    int heart_rate;
    int steps;
};

void add_workout(struct workout *workouts, int num_workouts, char *name, int duration, int calories) {
    if (num_workouts >= MAX_WORKOUTS) {
        printf("Error: Cannot add more workouts.\n");
        return;
    }
    strcpy(workouts[num_workouts].name, name);
    workouts[num_workouts].duration = duration;
    workouts[num_workouts].calories = calories;
    num_workouts++;
}

void add_sample(struct sample *samples, int num_samples, int heart_rate, int steps) {
    if (num_samples >= MAX_SAMPLES) {
        printf("Error: Cannot add more samples.\n");
        return;
    }
    samples[num_samples].heart_rate = heart_rate;
    samples[num_samples].steps = steps;
    num_samples++;
}

void display_workouts(struct workout *workouts, int num_workouts) {
    printf("Workouts:\n");
    for (int i = 0; i < num_workouts; i++) {
        printf("%s - %d minutes - %d calories\n", workouts[i].name, workouts[i].duration, workouts[i].calories);
    }
}

void display_samples(struct sample *samples, int num_samples) {
    printf("Samples:\n");
    for (int i = 0; i < num_samples; i++) {
        printf("Heart rate: %d, Steps: %d\n", samples[i].heart_rate, samples[i].steps);
    }
}

int main() {
    struct workout workouts[MAX_WORKOUTS];
    int num_workouts = 0;

    struct sample samples[MAX_SAMPLES];
    int num_samples = 0;

    add_workout(workouts, num_workouts, "Running", 30, 300);
    add_workout(workouts, num_workouts, "Cycling", 45, 400);
    add_workout(workouts, num_workouts, "Swimming", 60, 500);

    add_sample(samples, num_samples, 120, 2000);
    add_sample(samples, num_samples, 140, 3000);
    add_sample(samples, num_samples, 160, 4000);

    display_workouts(workouts, num_workouts);
    display_samples(samples, num_samples);

    return 0;
}