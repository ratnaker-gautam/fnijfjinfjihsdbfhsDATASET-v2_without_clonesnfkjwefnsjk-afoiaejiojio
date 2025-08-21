//GPT-4o-mini DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_LOCATIONS 10

// Function to calculate probability of alien invasion
float calculate_inv_probability(int num_locations, float *alien_signatures, float *local_defense) {
    float total_probability = 0.0f;
    for(int i = 0; i < num_locations; i++) {
        float invasion_risk = alien_signatures[i] / (alien_signatures[i] + local_defense[i]);
        total_probability += invasion_risk;
    }
    return total_probability / num_locations; // Average probability
}

// Function to display the result in a Sherlock Holmes style
void display_result(float probability) {
    printf("\nElementary, my dear Watson!\n");
    printf("The calculated probability of an alien invasion is: %.2f%%\n", probability * 100);
    printf("Perplexing events transpire within the cosmos, and we must remain vigilant.\n");
}

// Function to initialize the alien signatures and local defense parameters
void initialize_data(float *alien_signatures, float *local_defense, int num_locations) {
    srand(time(NULL));
    for(int i = 0; i < num_locations; i++) {
        // Random alien signature between 1 and 100
        alien_signatures[i] = (float)(rand() % 100 + 1);
        // Random local defense between 1 and 100
        local_defense[i] = (float)(rand() % 100 + 1);
    }
}

// Function to print the details in a detailed fashion
void print_details(float *alien_signatures, float *local_defense, int num_locations) {
    printf("\nDetailed Analysis:\n");
    printf("Location  | Alien Signatures | Local Defense | Invasion Risk\n");
    printf("--------------------------------------------------------------\n");
    for(int i = 0; i < num_locations; i++) {
        float risk = alien_signatures[i] / (alien_signatures[i] + local_defense[i]) * 100;
        printf("%-10d | %-17.2f | %-12.2f | %-13.2f%%\n", 
            i + 1, alien_signatures[i], local_defense[i], risk);
    }
}

int main() {
    float alien_signatures[MAX_LOCATIONS];
    float local_defense[MAX_LOCATIONS];
    int num_locations = MAX_LOCATIONS;

    // Initializing data
    initialize_data(alien_signatures, local_defense, num_locations);

    // Calculate invasion probability
    float invasion_probability = calculate_inv_probability(num_locations, alien_signatures, local_defense);

    // Display the detailed analysis of alien signatures and defense systems
    print_details(alien_signatures, local_defense, num_locations);
    
    // Display the result in a Sherlock Holmes style
    display_result(invasion_probability);

    return 0;
}