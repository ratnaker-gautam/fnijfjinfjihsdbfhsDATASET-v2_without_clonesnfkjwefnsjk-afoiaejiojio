//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: Claude Shannon
/* Alien Invasion Probability Calculator */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define TRUE 1
#define FALSE 0
#define MAX_TRIES 1000
#define MAX_DISTANCE 1000
#define MIN_DISTANCE 1
#define NUM_ALIENS 10
#define INVASION_THRESHOLD 7

int invasion_occurred = FALSE;
int num_invaders = 0;
int num_tries = 0;
int distances[NUM_ALIENS];

void init_distances() {
    int i;
    for (i = 0; i < NUM_ALIENS; i++) {
        distances[i] = rand() % MAX_DISTANCE + MIN_DISTANCE;
    }
}

int is_invasion_imminent() {
    int i;
    int min_distance = MAX_DISTANCE;
    for (i = 0; i < NUM_ALIENS; i++) {
        if (distances[i] < min_distance) {
            min_distance = distances[i];
        }
    }
    return min_distance <= MIN_DISTANCE;
}

int main() {
    srand(time(NULL));
    init_distances();

    while (!invasion_occurred && num_tries < MAX_TRIES) {
        num_tries++;
        int invasion_detected = FALSE;
        int i;
        for (i = 0; i < NUM_ALIENS; i++) {
            if (distances[i] <= MIN_DISTANCE) {
                invasion_detected = TRUE;
                break;
            }
        }
        if (invasion_detected) {
            invasion_occurred = TRUE;
            num_invaders = NUM_ALIENS;
        } else if (is_invasion_imminent()) {
            invasion_occurred = TRUE;
            num_invaders = 0;
        }
    }

    printf("Alien invasion probability: %d%%\n", (int)(((float)num_tries / MAX_TRIES) * 100.0));
    if (invasion_occurred) {
        printf("Invasion detected! %d aliens within %d units.\n", num_invaders, MIN_DISTANCE);
    } else {
        printf("No invasion detected.\n");
    }

    return 0;
}