//MISTRAL-7B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

// Function to calculate the probability of an alien invasion
double calculate_alien_invasion_probability(void) {
    srand(time(NULL)); // Seed the random number generator

    double earth_population = 7.8e9; // Earth's population in people
    double alien_ships_per_day = 1e12; // Estimated number of alien ships per day
    double earth_area = 510.1e12; // Earth's surface area in square meters
    double alien_size = 10.0; // Average size of an alien spaceship in meters

    double alien_ships_on_earth = alien_ships_per_day * (24 * 60 * 60); // Number of alien ships on Earth at any given moment
    double alien_density = alien_ships_on_earth / earth_area; // Alien ship density on Earth

    double human_density = earth_population / earth_area; // Human density on Earth

    double alien_aggression_factor = 0.01; // Probability of an alien ship being aggressive

    double probability = 0.0;

    for (int i = 0; i < 1e9; i++) { // Simulate a large number of possible alien encounters
        double random_x = (double) rand() / RAND_MAX;
        double random_y = (double) rand() / RAND_MAX;

        if (pow(random_x, 2.0) + pow(random_y, 2.0) < pow(alien_size / 2.0, 2.0) && // Check if a random point is inside an alien ship
            rand() % 10000 < alien_aggression_factor * 10000) { // Check if the alien ship is aggressive
            probability += human_density; // If so, add the human density to the probability
        }
    }

    probability /= pow(10.0, 9.0); // Divide by the total number of simulations to get a probability

    return probability;
}

int main(void) {
    printf("Cheerfully calculating the probability of an alien invasion...\n");
    double probability = calculate_alien_invasion_probability();
    printf("The probability of an alien invasion is: %.12f\n", probability);
    if (probability > 0.5) {
        printf("Look out! The aliens are coming!\n");
    } else {
        printf("Don't worry, the chances of an alien invasion are low.\n");
    }
    printf("Calculation complete! Have a nice day!\n");
    return 0;
}