//GPT-4o-mini DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_YEARS 100
#define ALIEN_INVADE_PROBABILITY 0.05

// Function prototypes
double calculate_invade_probability(int years);
void display_result(double probability, int years);

// Main function
int main() {
    int years;
    char input[10];
    
    printf("Welcome to the Alien Invasion Probability Calculator!\n");
    
    while (1) {
        printf("Enter the number of years (1 - %d) to estimate the probability of an alien invasion: ", MAX_YEARS);
        fgets(input, sizeof(input), stdin);
        
        // Validate user input
        if (sscanf(input, "%d", &years) != 1 || years < 1 || years > MAX_YEARS) {
            printf("Invalid input. Please enter a number between 1 and %d.\n", MAX_YEARS);
            continue;
        }
        
        break;  // Valid input, exit loop
    }
    
    // Calculate the probability of alien invasion
    double probability = calculate_invade_probability(years);
    
    // Display the result to the user
    display_result(probability, years);
    
    // Exit program
    return 0;
}

// Function to calculate the probability of alien invasion
double calculate_invade_probability(int years) {
    double non_invasion_probability = 1.0 - ALIEN_INVADE_PROBABILITY;
    double total_probability = 1.0 - (pow(non_invasion_probability, years));
    
    return total_probability * 100; // Convert to percentage
}

// Function to display the result
void display_result(double probability, int years) {
    printf("After %d years, the probability of an alien invasion is approximately %.2f%%.\n", years, probability);
    
    if (probability > 50) {
        printf("Warning: It seems like we should be prepared for an invasion!\n");
    } else {
        printf("Looks like we are safe for a while!\n");
    }
}

// Security and cleanup function (if needed in larger programs)
void cleanup() {
    // Implement any necessary cleanup here
}