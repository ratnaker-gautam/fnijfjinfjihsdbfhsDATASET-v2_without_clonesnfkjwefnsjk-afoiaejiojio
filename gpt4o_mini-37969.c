//GPT-4o-mini DATASET v1.0 Category: Greedy Algorithms ; Style: surprised
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int id;         // Location ID
    int treasure;   // Amount of treasure at the location
    int cost;       // Cost to access the location
    double value;   // Value ratio of treasure to cost
} Location;

// Function to compare locations based on their value ratio
int compare(const void *a, const void *b) {
    Location *locA = (Location *)a;
    Location *locB = (Location *)b;
    
    if (locB->value < locA->value) return -1;
    if (locB->value > locA->value) return 1;
    return 0;
}

// Function to perform a greedy search for treasures
void treasureHunt(Location *locations, int n, int budget) {
    int totalTreasure = 0;
    printf("Embarking on a treasure hunt with a budget of %d...\n", budget);
    
    // Sort locations based on their value (treasure/cost) in descending order
    qsort(locations, n, sizeof(Location), compare);
    
    for (int i = 0; i < n; i++) {
        if (locations[i].cost <= budget) {
            budget -= locations[i].cost;  // Deduct cost from budget
            totalTreasure += locations[i].treasure;  // Collect treasure
            printf("Collected treasure of %d from location %d!\n", locations[i].treasure, locations[i].id);
        } else {
            printf("Insufficient budget to access location %d. Skipping...\n", locations[i].id);
        }
    }
    
    printf("Treasure hunt complete! Total treasure collected: %d\n", totalTreasure);
}

int main() {
    int n = 5;  // Number of locations
    int budget = 50;  // Hunter's budget
    
    // Create locations with ID, treasure amount, and cost
    Location locations[] = {
        {1, 60, 10},
        {2, 100, 20},
        {3, 120, 35},
        {4, 50, 5},
        {5, 30, 2}
    };
    
    // Calculate value for each location
    for (int i = 0; i < n; i++) {
        locations[i].value = (double)locations[i].treasure / locations[i].cost;
    }
    
    // Start the treasure hunt!
    treasureHunt(locations, n, budget);
    
    return 0;
}