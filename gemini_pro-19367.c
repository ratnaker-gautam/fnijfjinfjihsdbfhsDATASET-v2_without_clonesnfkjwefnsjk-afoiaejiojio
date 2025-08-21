//GEMINI-pro DATASET v1.0 Category: Searching algorithm ; Style: post-apocalyptic
// In the desolate wasteland of a post-apocalyptic world, survivors must scavenge for sustenance to survive.

#include <stdio.h>
#include <stdlib.h>

// Define the treacherous terrain to be searched, representing dilapidated buildings and debris-strewn streets.
int terrain[100][100];

// Initialize the wasteland with random obstacles and resources.
void generateWasteland() {
    for (int i = 0; i < 100; i++) {
        for (int j = 0; j < 100; j++) {
            terrain[i][j] = rand() % 10; // 0 = open space, 1-9 = obstacles/resources
        }
    }
}

// The scavenger's coordinates in the unforgiving wasteland.
typedef struct {
    int x;
    int y;
} Scavenger;

// Initialize the scavenger at the edge of the wasteland.
Scavenger scavenger = {0, 0};

// Define the valuable resources that the scavenger seeks.
#define FOOD 1
#define WATER 2
#define MEDICINE 3

// The scavenger's inventory to store the scavenged resources.
int inventory[3] = {0, 0, 0}; // [0] = food, [1] = water, [2] = medicine

// A function to determine if a given location on the wasteland is passable.
int isPassable(int x, int y) {
    return terrain[x][y] == 0;
}

// A function to perform a Depth-First Search (DFS) for resources in the wasteland.
int DFS(int x, int y) {
    // Mark the current location as visited.
    terrain[x][y] = -1;

    // Check for resources at the current location.
    if (terrain[x][y] == FOOD) {
        inventory[0]++; // Increment the food count in the scavenger's inventory.
        return 1; // Resource found.
    } else if (terrain[x][y] == WATER) {
        inventory[1]++; // Increment the water count in the scavenger's inventory.
        return 1; // Resource found.
    } else if (terrain[x][y] == MEDICINE) {
        inventory[2]++; // Increment the medicine count in the scavenger's inventory.
        return 1; // Resource found.
    }

    // Recursively explore adjacent locations if they are passable.
    int found = 0;
    if (isPassable(x + 1, y)) {
        found += DFS(x + 1, y);
    }
    if (isPassable(x - 1, y)) {
        found += DFS(x - 1, y);
    }
    if (isPassable(x, y + 1)) {
        found += DFS(x, y + 1);
    }
    if (isPassable(x, y - 1)) {
        found += DFS(x, y - 1);
    }

    return found; // Return the total number of resources found.
}

// The main function where the scavenger's treacherous journey unfolds.
int main() {
    // Generate the post-apocalyptic wasteland.
    generateWasteland();

    // Begin the scavenger's search for resources.
    int totalResources = DFS(scavenger.x, scavenger.y);

    // Report the scavenger's findings.
    printf("Scavenger found:\n");
    printf("Food: %d\n", inventory[0]);
    printf("Water: %d\n", inventory[1]);
    printf("Medicine: %d\n", inventory[2]);
    printf("Total resources found: %d\n", totalResources);

    return 0;
}