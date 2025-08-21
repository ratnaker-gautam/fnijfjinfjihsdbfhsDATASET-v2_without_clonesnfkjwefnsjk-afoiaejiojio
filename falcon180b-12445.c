//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ALIENS 100
#define MAX_ATTEMPTS 1000
#define PROBABILITY_THRESHOLD 0.5

struct alien {
    int x;
    int y;
    int z;
};

int main() {
    srand(time(NULL));

    // Initialize aliens
    struct alien aliens[MAX_ALIENS];
    for (int i = 0; i < MAX_ALIENS; i++) {
        aliens[i].x = rand() % 100;
        aliens[i].y = rand() % 100;
        aliens[i].z = rand() % 100;
    }

    // Calculate probability of invasion
    int attempts = 0;
    int successful_attempts = 0;

    while (attempts < MAX_ATTEMPTS) {
        int x = rand() % 100;
        int y = rand() % 100;
        int z = rand() % 100;

        int matches = 0;
        for (int i = 0; i < MAX_ALIENS; i++) {
            if (aliens[i].x == x && aliens[i].y == y && aliens[i].z == z) {
                matches++;
            }
        }

        if (matches >= PROBABILITY_THRESHOLD * MAX_ALIENS) {
            successful_attempts++;
        }

        attempts++;
    }

    // Print results
    double probability = (double) successful_attempts / attempts;
    printf("Probability of alien invasion: %.2f%%\n", probability * 100);

    return 0;
}