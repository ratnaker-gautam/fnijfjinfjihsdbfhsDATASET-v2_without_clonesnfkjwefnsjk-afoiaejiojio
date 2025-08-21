//GPT-4o-mini DATASET v1.0 Category: Greedy Algorithms ; Style: medieval
#include <stdio.h>
#include <stdlib.h>

// A structure to represent a treasure in the kingdom
struct Treasure {
    int worth; // Value of the treasure
    int weight; // Weight of the treasure
};

// Function to compare treasures by their value-to-weight ratio
int compare(const void *a, const void *b) {
    struct Treasure *treasureA = (struct Treasure *)a;
    struct Treasure *treasureB = (struct Treasure *)b;
    double ratioA = (double)treasureA->worth / treasureA->weight;
    double ratioB = (double)treasureB->worth / treasureB->weight;
    return (ratioB - ratioA) > 0 ? 1 : -1;
}

// Function to find the maximum value of treasures that can be carried
int maximizeTreasure(struct Treasure treasures[], int n, int capacity) {
    // Sort treasures by their value-to-weight ratio
    qsort(treasures, n, sizeof(struct Treasure), compare);

    int totalValue = 0; // Total value of treasures carried
    int totalWeight = 0; // Total weight of treasures carried

    printf("Commencing the greedy quest for treasures!\n");
    printf("The chosen treasures:\n");

    // Pick items while there is capacity left
    for (int i = 0; i < n; i++) {
        if (totalWeight + treasures[i].weight <= capacity) {
            totalWeight += treasures[i].weight;
            totalValue += treasures[i].worth;
            printf("Treasure of worth %d with weight %d has been added to the sack!\n", treasures[i].worth, treasures[i].weight);
        } else {
            printf("Alas! The treasure of worth %d with weight %d cannot be carried!\n", treasures[i].worth, treasures[i].weight);
        }
    }

    printf("The quest is complete! Total worth of treasures collected: %d\n", totalValue);
    return totalValue;
}

int main() {
    // The knights have found treasures from various lands
    struct Treasure treasures[] = {
        {60, 10},  // Worth: 60, Weight: 10
        {100, 20}, // Worth: 100, Weight: 20
        {120, 30}, // Worth: 120, Weight: 30
        {200, 40}, // Worth: 200, Weight: 40
        {80, 10},  // Worth: 80, Weight: 10
        {140, 30}  // Worth: 140, Weight: 30
    };

    int n = sizeof(treasures) / sizeof(treasures[0]);
    int capacity = 50; // Total weight capacity the knights can carry

    printf("The royal knights embark on their journey with a total carrying capacity of %d!\n", capacity);
    int maxTreasureValue = maximizeTreasure(treasures, n, capacity);

    printf("After gallant battles and searching deep within the dungeons, the knights return with a treasure worth: %d\n", maxTreasureValue);
    
    return 0;
}