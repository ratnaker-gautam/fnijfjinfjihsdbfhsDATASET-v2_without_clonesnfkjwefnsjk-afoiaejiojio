//GEMINI-pro DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_CHECK_IN_COUNTERS 5
#define NUM_BAGGAGE_CLAIM_BELTS 3
#define BAG_CHECK_IN_TIME_MEAN 5
#define BAG_CHECK_IN_TIME_SD 2
#define BAG_BAGGAGE_CLAIM_TIME_MEAN 7
#define BAG_BAGGAGE_CLAIM_TIME_SD 3

// Baggage struct
typedef struct Baggage {
    int id;
    time_t checkInTime;
    time_t baggageClaimTime;
    bool checkedIn;
    bool claimed;
} Baggage;

// Function to generate a random number from a normal distribution
double normalRand(double mean, double sd) {
    double u = ((double) rand() / (RAND_MAX)) * 2 - 1;
    double v = ((double) rand() / (RAND_MAX)) * 2 - 1;
    double r = u * u + v * v;
    if (r == 0 || r > 1) return normalRand(mean, sd);  // Resample if out of range
    double c = sqrt(-2 * log(r) / r);
    return mean + sd * u * c;
}

// Function to simulate the baggage check-in process
void checkInBags(Baggage* bags, int numBags, int numCounters) {
    int i, j;
    time_t currentTime = time(NULL);
    
    // Loop through the bags
    for (i = 0; i < numBags; i++) {
        // Generate a random check-in time
        bags[i].checkInTime = currentTime + normalRand(BAG_CHECK_IN_TIME_MEAN, BAG_CHECK_IN_TIME_SD);
        
        // Assign the bag to a check-in counter
        j = rand() % numCounters;
        
        // Update the bag's status
        bags[i].checkedIn = true;
    }
}

// Function to simulate the baggage claim process
void claimBags(Baggage* bags, int numBags, int numBelts) {
    int i, j;
    time_t currentTime = time(NULL);
    
    // Loop through the bags
    for (i = 0; i < numBags; i++) {
        // Generate a random baggage claim time
        bags[i].baggageClaimTime = currentTime + normalRand(BAG_BAGGAGE_CLAIM_TIME_MEAN, BAG_BAGGAGE_CLAIM_TIME_SD);
        
        // Assign the bag to a baggage claim belt
        j = rand() % numBelts;
        
        // Update the bag's status
        bags[i].claimed = true;
    }
}

// Main function
int main() {
    // Initialize the random number generator
    srand(time(NULL));
    
    // Create an array of bags
    Baggage bags[NUM_BAGS];
    
    // Check in the bags
    checkInBags(bags, NUM_BAGS, NUM_CHECK_IN_COUNTERS);
    
    // Claim the bags
    claimBags(bags, NUM_BAGS, NUM_BAGGAGE_CLAIM_BELTS);
    
    // Print the results
    for (int i = 0; i < NUM_BAGS; i++) {
        printf("Bag %d: Check-in time: %s, Baggage claim time: %s\n", 
            bags[i].id, ctime(&bags[i].checkInTime), ctime(&bags[i].baggageClaimTime));
    }
    
    return 0;
}