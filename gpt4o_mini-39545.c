//GPT-4o-mini DATASET v1.0 Category: Haunted House Simulator ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_ZONES 5
#define MAX_GHOSTS 3
#define NAME_LEN 50

typedef struct {
    char name[NAME_LEN];
    int fearLevel;
} Ghost;

typedef struct {
    char description[200];
    Ghost ghosts[MAX_GHOSTS];
    int ghostCount;
} Zone;

void initializeGhosts(Ghost *ghost) {
    strcpy(ghost->name, "Phantom");
    ghost->fearLevel = rand() % 100 + 1; // Fear level between 1 and 100
}

void createZones(Zone *zones) {
    strcpy(zones[0].description, "You enter the living room, where shadows twitch and flicker.");
    strcpy(zones[1].description, "The kitchen smells of decay and something moves behind the fridge.");
    strcpy(zones[2].description, "The basement is filled with whispers of those long gone.");
    strcpy(zones[3].description, "Upstairs in the hallway, a chill runs down your spine.");
    strcpy(zones[4].description, "In the attic, the air is thick and a presence looms overhead.");

    for (int i = 0; i < MAX_ZONES; i++) {
        zones[i].ghostCount = rand() % MAX_GHOSTS + 1; // Between 1 and 3 ghosts
        for (int j = 0; j < zones[i].ghostCount; j++) {
            initializeGhosts(&zones[i].ghosts[j]);
        }
    }
}

void playGame() {
    Zone zones[MAX_ZONES];
    createZones(zones);
    int currentZone = 0;

    printf("Welcome to the Haunted House Simulator!\n");
    printf("Dare to explore the spooky zones filled with ghosts... Press ENTER to proceed.\n");
    getchar(); // Wait for user to start

    while (1) {
        printf("\nYou are in: %s\n", zones[currentZone].description);
        printf("There are %d ghosts lurking here:\n", zones[currentZone].ghostCount);
        
        for (int i = 0; i < zones[currentZone].ghostCount; i++) {
            printf("  Ghost %d: %s - Fear Level: %d\n", i + 1, zones[currentZone].ghosts[i].name, zones[currentZone].ghosts[i].fearLevel);
        }

        printf("\nChoose an action:\n");
        printf("1. Move to the next zone\n");
        printf("2. Peek in a corner\n");
        printf("3. Scream and run away!\n");
        printf("Your choice: ");
        
        int choice;
        scanf("%d", &choice);
        
        if (choice == 1) {
            currentZone++;
            if (currentZone >= MAX_ZONES) {
                printf("You've explored all zones. The haunted house has no more secrets for you!\n");
                break;
            }
        } else if (choice == 2) {
            printf("You peek into a corner and see... something moving. It's a ghost with a fear level of %d, you are frightened!\n", zones[currentZone].ghosts[0].fearLevel);
        } else if (choice == 3) {
            printf("With a loud scream, you dash out of the haunted house! Game Over!\n");
            break;
        } else {
            printf("Invalid choice! Please try again.\n");
        }
    }
}

int main() {
    srand(time(NULL)); // Seed for random number generation
    playGame();
    return 0;
}