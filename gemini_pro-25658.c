//GEMINI-pro DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the number of possible outcomes for each event
#define NUM_PLANETS 100
#define NUM_ALIEN_RACES 10
#define NUM_INVASION_TYPES 5

// Define the probability of each event occurring
#define PROB_PLANET_HABITABLE 0.1
#define PROB_ALIEN_RACE_INTELLIGENT 0.01
#define PROB_INVASION_TYPE_HOSTILE 0.001

// Define the function to calculate the probability of an alien invasion
double calculate_invasion_probability() {
    // Initialize the probability to 0
    double probability = 0;

    // Loop through all possible outcomes for each event
    for (int planet = 0; planet < NUM_PLANETS; planet++) {
        for (int alien_race = 0; alien_race < NUM_ALIEN_RACES; alien_race++) {
            for (int invasion_type = 0; invasion_type < NUM_INVASION_TYPES; invasion_type++) {
                // Calculate the probability of this outcome
                double planet_probability = PROB_PLANET_HABITABLE;
                double alien_race_probability = PROB_ALIEN_RACE_INTELLIGENT;
                double invasion_type_probability = PROB_INVASION_TYPE_HOSTILE;
                double outcome_probability = planet_probability * alien_race_probability * invasion_type_probability;

                // Add the probability of this outcome to the total probability
                probability += outcome_probability;
            }
        }
    }

    // Return the total probability
    return probability;
}

// Define the main function
int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Calculate the probability of an alien invasion
    double invasion_probability = calculate_invasion_probability();
   
    // Print the probability of an alien invasion to the console
    printf("The probability of an alien invasion is %f%%\n", invasion_probability * 100);
    if (invasion_probability < 0.01) {
        printf("Phew! We're probably safe for now.\n");
    } else if (invasion_probability < 0.1) {
        printf("We should start keeping an eye on the skies.\n");
    } else if (invasion_probability < 0.5) {
        printf("Time to start building some bunkers!\n");
    } else {
        printf("We're doomed! Run for your lives!\n");
    }

    // Return 0 to indicate success
    return 0;
}