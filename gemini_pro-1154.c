//GEMINI-pro DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the constants used in the program
#define NUM_PLANETS 8
#define NUM_STARS 100
#define NUM_ALIENS 1000

// Define the structure used to store the data for each planet
typedef struct {
    double distance; // Distance from the star in light years
    double mass; // Mass of the planet in Earth masses
    double radius; // Radius of the planet in Earth radii
    double temperature; // Temperature of the planet in Kelvin
    int hasLife; // Flag indicating if the planet has life
} planet_t;

// Define the structure used to store the data for each star
typedef struct {
    double distance; // Distance from Earth in light years
    double mass; // Mass of the star in solar masses
    double radius; // Radius of the star in solar radii
    double temperature; // Temperature of the star in Kelvin
} star_t;

// Define the structure used to store the data for each alien
typedef struct {
    double distance; // Distance from Earth in light years
    double speed; // Speed of the alien in light years per year
    double size; // Size of the alien in meters
    double intelligence; // Intelligence of the alien on a scale of 0 to 1
    int hostile; // Flag indicating if the alien is hostile
} alien_t;

// Function to generate a random number between two values
double rand_range(double min, double max) {
    return min + (max - min) * rand() / (RAND_MAX + 1.0);
}

// Function to generate a random planet
planet_t generate_planet(star_t *star) {
    planet_t planet;

    // Generate the distance from the star
    planet.distance = rand_range(0.1, 10.0);

    // Generate the mass of the planet
    planet.mass = rand_range(0.1, 10.0);

    // Generate the radius of the planet
    planet.radius = rand_range(0.1, 10.0);

    // Generate the temperature of the planet
    planet.temperature = rand_range(100.0, 1000.0);

    // Generate the flag indicating if the planet has life
    planet.hasLife = rand() % 2;

    return planet;
}

// Function to generate a random star
star_t generate_star() {
    star_t star;

    // Generate the distance from Earth
    star.distance = rand_range(10.0, 1000.0);

    // Generate the mass of the star
    star.mass = rand_range(0.1, 100.0);

    // Generate the radius of the star
    star.radius = rand_range(0.1, 100.0);

    // Generate the temperature of the star
    star.temperature = rand_range(1000.0, 10000.0);

    return star;
}

// Function to generate a random alien
alien_t generate_alien() {
    alien_t alien;

    // Generate the distance from Earth
    alien.distance = rand_range(10.0, 1000.0);

    // Generate the speed of the alien
    alien.speed = rand_range(0.1, 10.0);

    // Generate the size of the alien
    alien.size = rand_range(0.1, 10.0);

    // Generate the intelligence of the alien
    alien.intelligence = rand_range(0.0, 1.0);

    // Generate the flag indicating if the alien is hostile
    alien.hostile = rand() % 2;

    return alien;
}

// Function to calculate the probability of an alien invasion
double calculate_invasion_probability(planet_t *planets, star_t *stars, alien_t *aliens) {
    double probability = 0.0;

    // Loop through each planet
    for (int i = 0; i < NUM_PLANETS; i++) {
        // If the planet has life, then there is a chance of an alien invasion
        if (planets[i].hasLife) {
            // Loop through each star
            for (int j = 0; j < NUM_STARS; j++) {
                // If the star is close enough to the planet, then there is a chance of an alien invasion
                if (stars[j].distance < planets[i].distance * 10.0) {
                    // Loop through each alien
                    for (int k = 0; k < NUM_ALIENS; k++) {
                        // If the alien is hostile and is close enough to the star, then there is a chance of an alien invasion
                        if (aliens[k].hostile && aliens[k].distance < stars[j].distance * 10.0) {
                            // Calculate the probability of an alien invasion
                            double p = aliens[k].intelligence * aliens[k].speed * stars[j].mass / planets[i].mass;

                            // Add the probability to the total probability
                            probability += p;
                        }
                    }
                }
            }
        }
    }

    return probability;
}

// Main function
int main() {
    // Set the random seed
    srand(time(NULL));

    // Generate the planets
    planet_t planets[NUM_PLANETS];
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i] = generate_planet(NULL);
    }

    // Generate the stars
    star_t stars[NUM_STARS];
    for (int i = 0; i < NUM_STARS; i++) {
        stars[i] = generate_star();
    }

    // Generate the aliens
    alien_t aliens[NUM_ALIENS];
    for (int i = 0; i < NUM_ALIENS; i++) {
        aliens[i] = generate_alien();
    }

    // Calculate the probability of an alien invasion
    double probability = calculate_invasion_probability(planets, stars, aliens);

    // Print the probability of an alien invasion
    printf("The probability of an alien invasion is %f%%\n", probability * 100.0);

    return 0;
}