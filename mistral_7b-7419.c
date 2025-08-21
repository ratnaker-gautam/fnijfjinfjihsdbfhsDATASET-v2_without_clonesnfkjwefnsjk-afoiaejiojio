//MISTRAL-7B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <stdbool.h>

#define NUM_STARS 4500 // Approximate number of visible stars in the night sky
#define ALIEN_FREQUENCY 0.000001 // Probability of a star having an alien civilization

typedef struct {
    double x;
    double y;
} star_t;

void calculate_probability(star_t *stars, int num_stars);

int main() {
    // Initialize random seed
    srand(time(NULL));

    // Allocate memory for star array
    star_t *stars = (star_t *)calloc(NUM_STARS, sizeof(star_t));

    if (!stars) {
        fprintf(stderr, "Memory allocation failed.\n");
        return 1;
    }

    // Generate random star coordinates
    for (int i = 0; i < NUM_STARS; i++) {
        stars[i].x = (double)rand() / RAND_MAX * 100.0;
        stars[i].y = (double)rand() / RAND_MAX * 100.0;
    }

    // Calculate invasion probability
    calculate_probability(stars, NUM_STARS);

    // Free allocated memory
    free(stars);

    return 0;
}

void calculate_probability(star_t *stars, int num_stars) {
    int num_aliens = 0;

    printf("Calculating Alien Invasion Probability...\n");

    for (int i = 0; i < num_stars; i++) {
        // Check if a star has an alien civilization
        if (rand() / (double)RAND_MAX < ALIEN_FREQUENCY) {
            num_aliens++;
        }
    }

    // Calculate and print the probability
    double invasion_probability = ((double)num_aliens / num_stars) * 100.0;
    printf("Alien Invasion Probability: %.2f%%\n", invasion_probability);
}