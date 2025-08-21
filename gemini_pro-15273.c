//GEMINI-pro DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the number of stars in the Milky Way galaxy
#define NUM_STARS 100000000000

// Define the probability of a star having a habitable planet
#define PROB_HABITABLE 0.1

// Define the probability of a habitable planet having intelligent life
#define PROB_INTELLIGENT 0.001

// Define the probability of intelligent life developing space travel
#define PROB_SPACE_TRAVEL 0.0001

// Define the probability of extraterrestrial life visiting Earth
#define PROB_VISIT 0.00001

// Calculate the probability of an alien invasion
double calc_invasion_prob() {
    double prob_invasion;

    // Calculate the probability of a habitable planet
    double prob_habitable = NUM_STARS * PROB_HABITABLE;

    // Calculate the probability of a planet with intelligent life
    double prob_intelligent = prob_habitable * PROB_INTELLIGENT;

    // Calculate the probability of a planet with space travel
    double prob_space_travel = prob_intelligent * PROB_SPACE_TRAVEL;

    // Calculate the probability of an alien visit
    double prob_visit = prob_space_travel * PROB_VISIT;

    // Calculate the probability of an invasion
    prob_invasion = prob_visit * (1 - pow(1 - PROB_VISIT, NUM_STARS));

    return prob_invasion;
}

// Print the results
void print_results(double prob_invasion) {
    printf("The probability of an alien invasion is %f\n", prob_invasion);
}

// Main function
int main() {
    // Calculate the probability of an invasion
    double prob_invasion = calc_invasion_prob();

    // Print the results
    print_results(prob_invasion);

    return 0;
}