//GEMINI-pro DATASET v1.0 Category: Fitness Tracker ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define MAX_STEPS 100000
#define MAX_HEARTRATE 220

struct fitness_tracker {
    uint32_t steps;
    uint8_t heartrate;
    char *name;
};

struct fitness_tracker *create_fitness_tracker(char *name) {
    struct fitness_tracker *tracker = malloc(sizeof(struct fitness_tracker));
    if (tracker == NULL) {
        return NULL;
    }

    tracker->steps = 0;
    tracker->heartrate = 0;
    tracker->name = strdup(name);
    if (tracker->name == NULL) {
        free(tracker);
        return NULL;
    }

    return tracker;
}

void destroy_fitness_tracker(struct fitness_tracker *tracker) {
    if (tracker == NULL) {
        return;
    }

    free(tracker->name);
    free(tracker);
}

int main(void) {
    struct fitness_tracker *tracker = create_fitness_tracker("John Doe");
    if (tracker == NULL) {
        fprintf(stderr, "Error creating fitness tracker\n");
        return EXIT_FAILURE;
    }

    // Simulate some activity
    tracker->steps += 1000;
    tracker->heartrate += 10;

    // Print the fitness data
    printf("Name: %s\n", tracker->name);
    printf("Steps: %u\n", tracker->steps);
    printf("Heart rate: %u\n", tracker->heartrate);

    destroy_fitness_tracker(tracker);

    return EXIT_SUCCESS;
}