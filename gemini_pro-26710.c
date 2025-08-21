//GEMINI-pro DATASET v1.0 Category: Procedural Space Adventure ; Style: enthusiastic
// Prepare for a thrilling Procedural Space Adventure!

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the vastness of space
#define GALAXY_SIZE 1000

// Create our dynamic star system
typedef struct Star {
    int x, y, z;     // Galactic coordinates
    char name[30]; // A cosmic moniker
} Star;

Star galaxy[GALAXY_SIZE];

// Generate our sparkling star system
void generateGalaxy() {
    srand(time(NULL)); // Seed the cosmic chaos
    for (int i = 0; i < GALAXY_SIZE; i++) {
        galaxy[i].x = rand() % GALAXY_SIZE;
        galaxy[i].y = rand() % GALAXY_SIZE;
        galaxy[i].z = rand() % GALAXY_SIZE;
        sprintf(galaxy[i].name, "Star %d", i);
    }
}

// Embark on our space adventure with gusto!
int main() {
    generateGalaxy(); // Let the stars ignite!

    printf("Welcome, intrepid space explorer! Get ready to chart the vastness of our simulated galaxy! Brace yourself for stellar encounters and cosmic discoveries!\n");

    // Player's cosmic vessel
    int shipX = 0, shipY = 0, shipZ = 0;

    while (1) { // Our infinite journey begins
        int choice;
        printf("\nYour coordinates: (%d, %d, %d). Options:\n1. Warp (Random Jump)\n2. Explore Nearest Star\n3. Exit\n", shipX, shipY, shipZ);
        scanf("%d", &choice);

        switch (choice) {
            case 1: // Engage the warp drive!
                shipX = rand() % GALAXY_SIZE;
                shipY = rand() % GALAXY_SIZE;
                shipZ = rand() % GALAXY_SIZE;
                printf("Warping to (%d, %d, %d)!\n", shipX, shipY, shipZ);
                break;

            case 2: // Investigate the celestial wonders nearby
                int nearestStar = -1, nearestDistance = GALAXY_SIZE * GALAXY_SIZE * GALAXY_SIZE;
                for (int i = 0; i < GALAXY_SIZE; i++) {
                    int dx = shipX - galaxy[i].x;
                    int dy = shipY - galaxy[i].y;
                    int dz = shipZ - galaxy[i].z;
                    int distance = dx * dx + dy * dy + dz * dz;
                    if (distance < nearestDistance && distance != 0) {
                        nearestStar = i;
                        nearestDistance = distance;
                    }
                }

                if (nearestStar != -1) {
                    printf("Exploring %s at (%d, %d, %d)!\n", galaxy[nearestStar].name, galaxy[nearestStar].x, galaxy[nearestStar].y, galaxy[nearestStar].z);
                    // Add your custom exploration logic here!
                } else {
                    printf("No stars in range!\n");
                }
                break;

            case 3: // Time to return to reality
                printf("Safe travels, space explorer! May the stars guide your path.\n");
                return 0;

            default:
                printf("Invalid input. Please choose a valid option.\n");
        }
    }

    return 0;
}