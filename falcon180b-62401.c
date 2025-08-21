//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 1000
#define NUM_PLANES 10
#define NUM_BAGGAGES_PER_PLANE 200
#define NUM_BAGGAGE_TYPES 3
#define NUM_DELAYS 5
#define DELAY_TIME 5

typedef struct {
    int id;
    int type;
    int plane;
} Baggage;

Baggage baggage[NUM_BAGS];
int num_baggage[NUM_BAGGAGES_PER_PLANE];
int num_baggage_types[NUM_BAGGAGE_TYPES];
int num_delays[NUM_DELAYS];

int main() {
    srand(time(0));
    int i, j, k;

    // Initialize baggage
    for (i = 0; i < NUM_BAGS; i++) {
        baggage[i].id = i;
        baggage[i].type = rand() % NUM_BAGGAGE_TYPES;
        baggage[i].plane = -1;
    }

    // Initialize baggage per plane
    for (i = 0; i < NUM_PLANES; i++) {
        num_baggage[i] = 0;
    }

    // Initialize baggage types
    for (i = 0; i < NUM_BAGGAGE_TYPES; i++) {
        num_baggage_types[i] = 0;
    }

    // Initialize delays
    for (i = 0; i < NUM_DELAYS; i++) {
        num_delays[i] = 0;
    }

    // Simulate baggage handling
    for (i = 0; i < NUM_BAGS; i++) {
        // Assign baggage to plane
        int plane = rand() % NUM_PLANES;
        baggage[i].plane = plane;
        num_baggage[plane]++;

        // Update baggage types
        baggage[i].type = rand() % NUM_BAGGAGE_TYPES;
        num_baggage_types[baggage[i].type]++;

        // Check for delays
        int delay_time = rand() % DELAY_TIME + 1;
        for (j = 0; j < NUM_DELAYS; j++) {
            if (rand() % 2 == 0) {
                num_delays[j]++;
                delay_time += DELAY_TIME;
            }
        }

        // Print results
        printf("Baggage %d assigned to plane %d, type %d, delayed by %d seconds.\n", i, plane, baggage[i].type, delay_time);
    }

    // Print summary
    printf("\nSummary:\n");
    for (i = 0; i < NUM_PLANES; i++) {
        printf("Plane %d handled %d baggage.\n", i, num_baggage[i]);
    }
    for (i = 0; i < NUM_BAGGAGE_TYPES; i++) {
        printf("There were %d baggage of type %d.\n", num_baggage_types[i], i);
    }
    for (i = 0; i < NUM_DELAYS; i++) {
        printf("There were %d delays of %d seconds.\n", num_delays[i], DELAY_TIME);
    }

    return 0;
}