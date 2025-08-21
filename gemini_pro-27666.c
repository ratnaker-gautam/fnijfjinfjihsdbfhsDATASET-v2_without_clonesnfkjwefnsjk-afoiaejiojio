//GEMINI-pro DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Astronomical constants
#define G 6.67408e-11  // Gravitational constant (m^3 kg^-1 s^-2)
#define c 299792458    // Speed of light (m s^-1)
#define AU 1.496e11    // Astronomical unit (m)

// Population constants
#define PopDensStar 0.0015  // Avg. stellar population density (stars per pc^3)
#define PopDensPlanet 0.0017 // Avg. planetary population density (planets per star)
#define PopDensLife 0.0001   // Avg. life-bearing planet density (planets per planet)
#define PopDensIntel 0.00001 // Avg. intelligent life-bearing planet density (planets per planet)

// Technological constants
#define ProbDetect 0.001    // Probability of alien civilization detecting Earth
#define ProbContact 0.0001   // Probability of alien civilization contacting Earth
#define ProbInvasion 0.00001 // Probability of alien civilization invading Earth

// Simulation parameters
#define NumGalaxies 1000    // Number of galaxies in simulation
#define NumStarsGalaxy 10000 // Average number of stars per galaxy
#define NumPlanetsStar 10    // Average number of planets per star
#define NumLifePlanetsPlanet 1 // Average number of life-bearing planets per planet
#define NumIntelPlanetsLife 1  // Average number of intelligent life-bearing planets per planet

int main() {
    // Seed random number generator
    srand(time(NULL));

    // Initialize simulation variables
    int numGalaxies = NumGalaxies;
    double numStarsGalaxy = NumStarsGalaxy;
    int numPlanetsStar = NumPlanetsStar;
    int numLifePlanetsPlanet = NumLifePlanetsPlanet;
    int numIntelPlanetsLife = NumIntelPlanetsLife;
    double probDetect = ProbDetect;
    double probContact = ProbContact;
    double probInvasion = ProbInvasion;
    double probability = 0.0;

    // Run simulation
    for (int i = 0; i < numGalaxies; i++) {
        // Calculate number of stars in galaxy
        int numStars = (int)(numStarsGalaxy * (rand() / (double)RAND_MAX));

        // Calculate number of planets in galaxy
        int numPlanets = numStars * numPlanetsStar;

        // Calculate number of life-bearing planets in galaxy
        int numLifePlanets = numPlanets * numLifePlanetsPlanet;

        // Calculate number of intelligent life-bearing planets in galaxy
        int numIntelPlanets = numLifePlanets * numIntelPlanetsLife;

        // Calculate probability of alien civilization detecting Earth
        double prob_detect = 1.0 - pow(1.0 - probDetect, numIntelPlanets);

        // Calculate probability of alien civilization contacting Earth
        double prob_contact = 1.0 - pow(1.0 - probContact, numIntelPlanets * prob_detect);

        // Calculate probability of alien civilization invading Earth
        double prob_invasion = 1.0 - pow(1.0 - probInvasion, numIntelPlanets * prob_contact);

        // Update probability
        probability += prob_invasion;
    }

    // Print probability
    printf("Probability of alien invasion: %.10f\n", probability);

    return 0;
}