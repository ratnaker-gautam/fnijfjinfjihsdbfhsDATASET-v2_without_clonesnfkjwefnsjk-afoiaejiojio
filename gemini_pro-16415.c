//GEMINI-pro DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Constants
#define NUM_STARS 1000000000000
#define NUM_PLANETS_PER_STAR 10
#define PROB_LIFE_PER_PLANET 0.0001
#define PROB_INTELLIGENT_LIFE_PER_PLANET 0.00001
#define PROB_TECHNOLOGICAL_LIFE_PER_PLANET 0.000001
#define PROB_WARLIKE_LIFE_PER_PLANET 0.0000001

// Function prototypes
double calculate_num_life_bearing_planets();
double calculate_num_intelligent_life_bearing_planets();
double calculate_num_technological_life_bearing_planets();
double calculate_num_warlike_life_bearing_planets();

// Main function
int main() {
    // Calculate the number of life-bearing planets
    double num_life_bearing_planets = calculate_num_life_bearing_planets();

    // Calculate the number of intelligent life-bearing planets
    double num_intelligent_life_bearing_planets = calculate_num_intelligent_life_bearing_planets();

    // Calculate the number of technological life-bearing planets
    double num_technological_life_bearing_planets = calculate_num_technological_life_bearing_planets();

    // Calculate the number of warlike life-bearing planets
    double num_warlike_life_bearing_planets = calculate_num_warlike_life_bearing_planets();

    // Print the results
    printf("The number of life-bearing planets is: %f\n", num_life_bearing_planets);
    printf("The number of intelligent life-bearing planets is: %f\n", num_intelligent_life_bearing_planets);
    printf("The number of technological life-bearing planets is: %f\n", num_technological_life_bearing_planets);
    printf("The number of warlike life-bearing planets is: %f\n", num_warlike_life_bearing_planets);

    return 0;
}

// Function to calculate the number of life-bearing planets
double calculate_num_life_bearing_planets() {
    return NUM_STARS * NUM_PLANETS_PER_STAR * PROB_LIFE_PER_PLANET;
}

// Function to calculate the number of intelligent life-bearing planets
double calculate_num_intelligent_life_bearing_planets() {
    return NUM_STARS * NUM_PLANETS_PER_STAR * PROB_LIFE_PER_PLANET * PROB_INTELLIGENT_LIFE_PER_PLANET;
}

// Function to calculate the number of technological life-bearing planets
double calculate_num_technological_life_bearing_planets() {
    return NUM_STARS * NUM_PLANETS_PER_STAR * PROB_LIFE_PER_PLANET * PROB_INTELLIGENT_LIFE_PER_PLANET * PROB_TECHNOLOGICAL_LIFE_PER_PLANET;
}

// Function to calculate the number of warlike life-bearing planets
double calculate_num_warlike_life_bearing_planets() {
    return NUM_STARS * NUM_PLANETS_PER_STAR * PROB_LIFE_PER_PLANET * PROB_INTELLIGENT_LIFE_PER_PLANET * PROB_TECHNOLOGICAL_LIFE_PER_PLANET * PROB_WARLIKE_LIFE_PER_PLANET;
}