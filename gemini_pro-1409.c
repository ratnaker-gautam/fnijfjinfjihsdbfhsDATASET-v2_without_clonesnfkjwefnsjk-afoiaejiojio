//GEMINI-pro DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the parameters for the simulation
#define NUM_STARS 1000000
#define NUM_ALIENS 100
#define NUM_INVASIONS 10000

// Define the data structures for the simulation
typedef struct {
    int x;
    int y;
    int z;
} star;

typedef struct {
    int x;
    int y;
    int z;
} alien;

// Define the functions for the simulation
void initialize_stars(star *stars);
void initialize_aliens(alien *aliens);
int calculate_distance(star *star1, star *star2);
int calculate_invasion_probability(star *stars, alien *aliens);

// Main function
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Initialize the stars and aliens
    star stars[NUM_STARS];
    alien aliens[NUM_ALIENS];
    initialize_stars(stars);
    initialize_aliens(aliens);

    // Calculate the invasion probability
    int invasion_probability = calculate_invasion_probability(stars, aliens);

    // Print the invasion probability
    printf("The invasion probability is %d%%\n", invasion_probability);

    return 0;
}

// Initialize the stars
void initialize_stars(star *stars) {
    for (int i = 0; i < NUM_STARS; i++) {
        stars[i].x = rand() % 10000;
        stars[i].y = rand() % 10000;
        stars[i].z = rand() % 10000;
    }
}

// Initialize the aliens
void initialize_aliens(alien *aliens) {
    for (int i = 0; i < NUM_ALIENS; i++) {
        aliens[i].x = rand() % 10000;
        aliens[i].y = rand() % 10000;
        aliens[i].z = rand() % 10000;
    }
}

// Calculate the distance between two stars
int calculate_distance(star *star1, star *star2) {
    int dx = star1->x - star2->x;
    int dy = star1->y - star2->y;
    int dz = star1->z - star2->z;
    return sqrt(dx*dx + dy*dy + dz*dz);
}

// Calculate the invasion probability
int calculate_invasion_probability(star *stars, alien *aliens) {
    int num_invasions = 0;

    for (int i = 0; i < NUM_INVASIONS; i++) {
        // Select a random star
        int star_index = rand() % NUM_STARS;
        star *star = &stars[star_index];

        // Select a random alien
        int alien_index = rand() % NUM_ALIENS;
        alien *alien = &aliens[alien_index];

        // Calculate the distance between the star and the alien
        int distance = calculate_distance(star, alien);

        // If the distance is less than 1000, then the alien will invade the star
        if (distance < 1000) {
            num_invasions++;
        }
    }

    // Calculate the invasion probability
    int invasion_probability = (num_invasions * 100) / NUM_INVASIONS;

    return invasion_probability;
}