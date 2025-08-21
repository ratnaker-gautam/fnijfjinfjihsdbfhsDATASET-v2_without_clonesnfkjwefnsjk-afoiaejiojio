//GPT-4o-mini DATASET v1.0 Category: Greedy Algorithms ; Style: medieval
#include <stdio.h>

#define MAX_KNIGHTS 10
#define MAX_GOLD 100

// A knight structure to hold the name and gold capacity of each knight.
struct Knight {
    char name[50];
    int goldCapacity;
};

// Function to compare two knights for the greedy selection
int compareKnights(const void *a, const void *b) {
    return ((struct Knight*)b)->goldCapacity - ((struct Knight*)a)->goldCapacity;
}

// Function to deploy knights for a quest
void deployKnights(struct Knight knights[], int numKnights, int goldAvailable) {
    printf("\nThe Quest Approaches:\n");
    printf("=========================================\n");

    int totalGoldDeployed = 0;
    int knightsDeployed = 0;

    for (int i = 0; i < numKnights; i++) {
        if (goldAvailable <= 0) {
            break;
        }
        
        // Check if knight can take all remaining gold available
        if (knights[i].goldCapacity <= goldAvailable) {
            printf("%s, brave knight, shall carry away %d gold pieces!\n", knights[i].name, knights[i].goldCapacity);
            totalGoldDeployed += knights[i].goldCapacity; // Increase total gold carried
            goldAvailable -= knights[i].goldCapacity; // Decrease available gold
            knightsDeployed++;
        } else {
            printf("%s, gallant knight, shall carry away %d gold pieces!\n", knights[i].name, goldAvailable);
            totalGoldDeployed += goldAvailable;
            goldAvailable = 0; // No gold left to carry
            knightsDeployed++;
        }
    }

    printf("=========================================\n");
    printf("Total gold deployed: %d pieces\n", totalGoldDeployed);
    printf("Knights deployed on this noble venture: %d\n", knightsDeployed);
}

int main() {
    // Creating an array of knights
    struct Knight knights[MAX_KNIGHTS] = {
        {"Sir Lancelot", 50},
        {"Lady Guinevere", 30},
        {"Sir Gawain", 20},
        {"Sir Percival", 70},
        {"Knight of the Round Table", 35},
        {"Sir Bedivere", 40},
        {"Sir Agravain", 45},
        {"Queen Morgana", 25},
        {"Sir Tristan", 60},
        {"Sir Galahad", 100}
    };

    int numKnights = 10;
    int goldAvailable = MAX_GOLD;

    // Sort knights using the greedy approach based on their gold capacities
    qsort(knights, numKnights, sizeof(struct Knight), compareKnights);

    // Deploy the knights for the quest
    deployKnights(knights, numKnights, goldAvailable);
    
    printf("\nThe quest was a success!\nMay the fortunes of our knights shine bright upon these lands.\n");
    
    return 0;
}