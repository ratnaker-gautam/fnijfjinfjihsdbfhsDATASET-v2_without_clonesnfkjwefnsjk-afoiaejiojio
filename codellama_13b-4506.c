//Code Llama-13B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Structure to represent an alien
typedef struct {
    int type; // 0: normal, 1: shape shifter
    int prob; // probability of being a shape shifter
} Alien;

// Function to generate a random number between 0 and 100
int random_num() {
    return rand() % 100;
}

// Function to calculate the probability of an alien being a shape shifter
int calculate_prob(Alien alien) {
    return random_num() <= alien.prob ? 1 : 0;
}

// Function to simulate an alien invasion
void simulate_invasion(int num_aliens, int prob_shifter) {
    // Initialize an array of aliens
    Alien aliens[num_aliens];

    // Initialize the probability of each alien being a shape shifter
    for (int i = 0; i < num_aliens; i++) {
        aliens[i].type = 0;
        aliens[i].prob = prob_shifter;
    }

    // Simulate the invasion
    for (int i = 0; i < num_aliens; i++) {
        // Check if the alien is a shape shifter
        if (calculate_prob(aliens[i])) {
            // If so, change its type to 1
            aliens[i].type = 1;
        }
    }

    // Print the results
    printf("Aliens:\n");
    for (int i = 0; i < num_aliens; i++) {
        printf("%d: type=%d, prob=%d\n", i, aliens[i].type, aliens[i].prob);
    }
}

// Main function
int main() {
    // Set the random seed
    srand(time(NULL));

    // Simulate an alien invasion with 100 aliens and a probability of 30% of being a shape shifter
    simulate_invasion(100, 30);

    return 0;
}