//GPT-4o-mini DATASET v1.0 Category: Recursive ; Style: medieval
#include <stdio.h>
#include <stdlib.h>

// Maximum depth of enchanted forest
#define MAX_DEPTH 10

// Function prototype for the noble knight's quest
int gatherGems(int currentDepth);

// The treasures the knight searches for
int treasures[MAX_DEPTH];

// Main function for the quest
int main() {
    printf("In a realm of magic and peril, a noble knight embarks on a quest...\n");
    printf("To gather enchanted gems hidden in the mystical forest!\n");
    
    // Start with an empty treasure map
    for (int i = 0; i < MAX_DEPTH; i++) {
        treasures[i] = 0; // 0 means no treasure found at this depth
    }

    int totalGems = gatherGems(0);
    printf("The knight has gathered a total of %d enchanted gems!\n", totalGems);

    return 0;
}

// Recursive function for the knight's journey
int gatherGems(int currentDepth) {
    // Base case: If the knight has reached the maximum depth
    if (currentDepth == MAX_DEPTH) {
        return 0;
    }

    // Every step deeper may reveal additional gems
    printf("At depth %d, the knight encounters a mystical glade...\n", currentDepth);
    int gemsFound;

    // Decision: The knight can either find a gem or not
    if (rand() % 2 == 0) { // Randomly decide if he finds a gem
        gemsFound = 1;
        treasures[currentDepth] = 1; // Gem found at this depth
        printf("Lo and behold! The knight has found a gem of brilliance at depth %d!\n", currentDepth);
    } else {
        gemsFound = 0;
        printf("Alas! No gem to be found at this depth %d. The knight must delve deeper...\n", currentDepth);
    }

    // The knight continues the quest
    int totalGems = gemsFound + gatherGems(currentDepth + 1);

    // Upon returning, report finds
    if (gemsFound) {
        printf("The knight returns from depth %d, carrying a gem!\n", currentDepth);
    } else {
        printf("The knight returns from depth %d empty-handed...\n", currentDepth);
    }

    // Return the total number of gems gathered
    return totalGems;
}