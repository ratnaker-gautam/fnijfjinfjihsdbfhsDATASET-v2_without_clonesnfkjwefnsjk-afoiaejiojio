//Falcon2-11B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: multivariable
#include <stdio.h>
#include <math.h>

// Define variables for input data
double year;
double population;
double population_growth;
double invader_population;
double invader_growth;
double earth_defenses;
double alien_defenses;

// Function to calculate probability of invasion
double calculate_probability(double year, double population, double population_growth, double invader_population, double invader_growth, double earth_defenses, double alien_defenses) {
    // Calculate invasion probability based on various factors
    double probability = 1 - exp(-(invader_population * invader_growth - earth_defenses * population_growth) * year);
    
    return probability;
}

int main() {
    // Get user input for variables
    printf("Enter the current year: ");
    scanf("%lf", &year);
    
    printf("Enter the current human population: ");
    scanf("%lf", &population);
    
    printf("Enter the population growth rate: ");
    scanf("%lf", &population_growth);
    
    printf("Enter the initial invader population: ");
    scanf("%lf", &invader_population);
    
    printf("Enter the invader growth rate: ");
    scanf("%lf", &invader_growth);
    
    printf("Enter the strength of Earth's defenses: ");
    scanf("%lf", &earth_defenses);
    
    printf("Enter the strength of alien defenses: ");
    scanf("%lf", &alien_defenses);
    
    // Calculate probability of invasion
    double probability = calculate_probability(year, population, population_growth, invader_population, invader_growth, earth_defenses, alien_defenses);
    
    // Print the result
    printf("The probability of an alien invasion this year is: %lf\n", probability);
    
    return 0;
}