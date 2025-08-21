//MISTRAL-7B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: enthusiastic
// Title: Alien Invasion Probability Calculator v1.0
// Description: A C program that calculates the probability of an alien invasion based on various cosmic factors.
// Disclaimer: This program is for entertainment purposes only and does not guarantee accurate results.
// Author: Cosmos Coder (cosmoscoder@cosmos.com)
// Date: 25th May, 2121

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

// Constants
#define NUM_STARS 1000000000
#define NUM_ALIENS 100
#define PROB_EARTH_ORBIT 0.0000003
#define PROB_ALIEN_LIFE 0.0001
#define PROB_ALIEN_TECH 0.001
#define PROB_ALIEN_AGGRESSION 0.01

// Structures
typedef struct {
    double x;
    double y;
} star_t;

// Function prototypes
double random_number(double min, double max);
star_t generate_star(void);
int is_alien_star(star_t star);
int main(void);

int main(void) {
    clock_t start = clock();
    int num_alien_stars = 0;
    star_t stars[NUM_STARS];

    // Generate NUM_STARS random stars
    for (int i = 0; i < NUM_STARS; i++) {
        stars[i] = generate_star();
    }

    // Calculate the probability of an alien invasion
    for (int i = 0; i < NUM_STARS; i++) {
        if (is_alien_star(stars[i])) {
            num_alien_stars++;
        }
    }

    double prob_alien_invasion = (double) num_alien_stars / NUM_STARS;
    printf("The probability of an alien invasion is %.10f\n", prob_alien_invasion);
    printf("This calculation took %.2fs\n", (double) (clock() - start) / CLOCKS_PER_SEC);

    return EXIT_SUCCESS;
}

star_t generate_star(void) {
    star_t star;
    double x = random_number(0.0, 1.0);
    double y = random_number(0.0, 1.0);
    star.x = x;
    star.y = y;
    return star;
}

int is_alien_star(star_t star) {
    // Check if the star is in the alien habitable zone
    double habitable_zone = log(random_number(0.0, 1.0)) / log(10.0);
    return (star.x < habitable_zone && star.y > PROB_EARTH_ORBIT &&
            random_number(0.0, 1.0) < PROB_ALIEN_LIFE &&
            random_number(0.0, 1.0) < PROB_ALIEN_TECH &&
            random_number(0.0, 1.0) < PROB_ALIEN_AGGRESSION);
}

double random_number(double min, double max) {
    return (double) rand() / RAND_MAX * (max - min) + min;
}