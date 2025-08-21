//GPT-4o-mini DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Structure to represent the characteristics of an alien race
typedef struct {
    char name[30];
    int aggression_level; // 1 to 10
    double technology_factor; // 1.0 to 10.0
    double population_factor; // estimated population of aliens
    double environmental_factor; // impact of their environment
} AlienRace;

// Function to calculate the probability of an alien invasion
double calculate_invasion_probability(AlienRace race) {
    double base_probability = 0.05; // 5% baseline chance of invasion

    double aggression_contribution = race.aggression_level * 0.02; // every level increases chance by 2%
    double technology_contribution = race.technology_factor * 0.1; // multiplied by 10%
    double population_contribution = log(race.population_factor + 1) * 0.03; // log scale effect
    double environmental_contribution = race.environmental_factor * 0.01; // minor influence

    double total_probability = base_probability + aggression_contribution + technology_contribution +
                               population_contribution + environmental_contribution;

    // Ensure that probability cannot exceed 100%
    if (total_probability > 1.0) {
        total_probability = 1.0;
    }

    return total_probability * 100; // returning percentage
}

// Function to input alien race details
void input_alien_race(AlienRace* race) {
    printf("Enter the name of the alien race: ");
    scanf("%s", race->name);

    printf("Enter aggression level (1-10): ");
    scanf("%d", &race->aggression_level);

    printf("Enter technology factor (1.0 to 10.0): ");
    scanf("%lf", &race->technology_factor);

    printf("Enter population factor (estimated population): ");
    scanf("%lf", &race->population_factor);

    printf("Enter environmental factor (1.0 to 10.0): ");
    scanf("%lf", &race->environmental_factor);
}

// Function to present the findings with a Sherlock Holmes flair
void present_findings(AlienRace race, double probability) {
    printf("\nElementary, my dear Watson!\n");
    printf("The alien race \"%s\" possesses an invasion probability of %.2lf%%.\n", race.name, probability);

    if (probability < 25.0) {
        printf("It appears that they pose a negligible threat!\n");
    } else if (probability < 50.0) {
        printf("Caution is advised; they might invade but not with certainty.\n");
    } else if (probability < 75.0) {
        printf("A significant threat indeed. We must prepare for possible conflict!\n");
    } else {
        printf("A dire circumstance has arisen! Prepare yourself, for the invasion draws near!\n");
    }
}

int main() {
    AlienRace alien;
    double invasion_probability;

    printf("Sherlock Holmes' Alien Invasion Probability Calculator\n");
    printf("===================================\n");

    // Input alien characteristics
    input_alien_race(&alien);

    // Calculate invasion probability
    invasion_probability = calculate_invasion_probability(alien);

    // Present findings with flair
    present_findings(alien, invasion_probability);

    return 0;
}