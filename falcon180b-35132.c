//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ATTRIBUTES 5
#define NUM_VALUES 7

// Function to generate a random number between 1 and n, inclusive
int rand_int(int n) {
    return rand() % n + 1;
}

// Function to generate a random value for an attribute
char rand_attribute(int attribute_index) {
    switch (attribute_index) {
        case 0:
            return rand_int(NUM_VALUES);
        case 1:
            return rand_int(NUM_VALUES);
        case 2:
            return rand_int(NUM_VALUES);
        case 3:
            return rand_int(NUM_VALUES);
        case 4:
            return rand_int(NUM_VALUES);
        default:
            return 0;
    }
}

// Function to generate a random alien
void rand_alien(char* alien) {
    for (int i = 0; i < NUM_ATTRIBUTES; i++) {
        alien[i] = rand_attribute(i);
    }
    alien[NUM_ATTRIBUTES] = '\0';
}

// Function to calculate the probability of an alien invasion
double invasion_probability(char* alien) {
    int num_matches = 0;
    for (int i = 0; i < NUM_ATTRIBUTES; i++) {
        if (alien[i] == '7') {
            num_matches++;
        }
    }
    return ((double) num_matches / NUM_ATTRIBUTES) * 100;
}

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Generate 10 random aliens and calculate their invasion probabilities
    char aliens[10][NUM_ATTRIBUTES + 1];
    for (int i = 0; i < 10; i++) {
        rand_alien(aliens[i]);
        printf("Alien %d: %s\n", i+1, aliens[i]);
        printf("Invasion probability: %.2f%%\n\n", invasion_probability(aliens[i]));
    }

    return 0;
}