//MISTRAL-7B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <stdbool.h>

// Function to calculate the probability of alien invasion based on various factors
double alien_invasion_probability(double earth_population, double alien_fleet_size, double detection_range, double speed_of_alien_ships) {
    double earth_surface_area = M_PI * pow(6371.0, 2.0); // Earth's surface area in square kilometers
    double alien_ships_per_square_km = alien_fleet_size / earth_surface_area; // Number of alien ships per square kilometer
    double undetected_ships = earth_surface_area * detection_range * alien_ships_per_square_km; // Number of undetected alien ships within detection range
    double time_to_invade = earth_surface_area / (speed_of_alien_ships * pow(60, 2)); // Time it takes for the aliens to invade Earth in minutes
    double probability = (undetected_ships / earth_population) * (time_to_invade / 60); // Probability of invasion based on the number of undetected ships and time to invasion
    return probability;
}

int main() {
    srand(time(NULL)); // Seed the random number generator with the current time

    printf("*************************************************\n");
    printf("*                                               *\n");
    printf("*          Happy Alien Invasion Probability Calc! *\n");
    printf("*                                               *\n");
    printf("*************************************************\n");

    double earth_population, alien_fleet_size, detection_range, speed_of_alien_ships;

    printf("Enter Earth's population: ");
    scanf("%lf", &earth_population);

    printf("Enter size of alien fleet: ");
    scanf("%lf", &alien_fleet_size);

    printf("Enter detection range of Earth's defenses (km): ");
    scanf("%lf", &detection_range);

    printf("Enter speed of alien ships (km/h): ");
    scanf("%lf", &speed_of_alien_ships);

    double probability = alien_invasion_probability(earth_population, alien_fleet_size, detection_range, speed_of_alien_ships);

    printf("The probability of alien invasion is %.2f%%\n", probability * 100);

    if (probability > 0.5) {
        printf("ALERT: High probability of alien invasion! Prepare for battle!\n");
    } else {
        printf("Relax, the probability of alien invasion is low. Have a nice day!\n");
    }

    return 0;
}