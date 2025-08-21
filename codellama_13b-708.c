//Code Llama-13B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: rigorous
// Alien Invasion Probability Calculator
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

// Define constants
#define INFINITE 1
#define MAX_ALIENS 1000
#define MAX_ATTACKS 100
#define MIN_PROB 0.0001
#define MAX_PROB 1.0

// Define structs
typedef struct {
    int aliens;
    int attacks;
    double prob;
} AlienInvasion;

// Define functions
void print_header();
void print_input_prompt();
void print_results(AlienInvasion *alien_invasion);
void calculate_probability(AlienInvasion *alien_invasion);

int main() {
    // Initialize variables
    AlienInvasion alien_invasion;
    alien_invasion.aliens = 0;
    alien_invasion.attacks = 0;
    alien_invasion.prob = 0.0;

    // Print header
    print_header();

    // Loop until the user enters an exit command
    while (1) {
        // Print input prompt
        print_input_prompt();

        // Get user input
        scanf("%d %d", &alien_invasion.aliens, &alien_invasion.attacks);

        // Check for exit command
        if (alien_invasion.aliens == INFINITE && alien_invasion.attacks == INFINITE) {
            break;
        }

        // Calculate probability
        calculate_probability(&alien_invasion);

        // Print results
        print_results(&alien_invasion);
    }

    return 0;
}

// Print header
void print_header() {
    printf("Alien Invasion Probability Calculator\n");
    printf("-----------------------------------\n");
    printf("\n");
}

// Print input prompt
void print_input_prompt() {
    printf("Enter number of aliens and attacks (enter 'inf' for infinite): ");
    printf("Aliens: ");
    printf("Attacks: ");
    printf("\n");
}

// Print results
void print_results(AlienInvasion *alien_invasion) {
    printf("Probability of alien invasion: %.4f\n", alien_invasion->prob);
    printf("\n");
}

// Calculate probability
void calculate_probability(AlienInvasion *alien_invasion) {
    // Check for infinite aliens
    if (alien_invasion->aliens == INFINITE) {
        alien_invasion->prob = 1.0;
        return;
    }

    // Check for infinite attacks
    if (alien_invasion->attacks == INFINITE) {
        alien_invasion->prob = 0.0;
        return;
    }

    // Calculate probability
    alien_invasion->prob = pow(1.0 - pow(1.0 - 1.0 / alien_invasion->aliens, alien_invasion->attacks), alien_invasion->aliens);
}