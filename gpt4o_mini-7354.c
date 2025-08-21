//GPT-4o-mini DATASET v1.0 Category: Game ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_STATIONS 10
#define MAX_CRYSTALS 5

typedef struct {
    char name[30];
    int crystals;
} Alien;

typedef struct {
    char name[30];
    int energyCrystals;
} SpaceStation;

void initializeStations(SpaceStation stations[]);
void initializeAliens(Alien aliens[]);
void scanStation(SpaceStation station);
int negotiate(SpaceStation station, Alien alien);
void printStatus(int playerEnergy, int collectedCrystals);
void clearBuffer();

int main() {
    srand(time(0)); // Seed for random number generation

    SpaceStation stations[MAX_STATIONS];
    Alien aliens[MAX_CRYSTALS];
    initializeStations(stations);
    initializeAliens(aliens);

    int playerEnergy = 100;
    int collectedCrystals = 0;
    int gameContinue = 1;

    printf("Welcome to the Galactic Exploration Game!\n");
    printf("You are a space explorer exploring alien space stations.\n\n");

    while (gameContinue) {
        printf("Choose an action:\n");
        printf("1. Scan Next Station\n");
        printf("2. Collect Energy Crystals\n");
        printf("3. View Status\n");
        printf("4. Exit Game\n");
        
        int choice;
        scanf("%d", &choice);
        clearBuffer();

        switch (choice) {
            case 1:
                for (int i = 0; i < MAX_STATIONS; i++) {
                    printf("Scanning %s...\n", stations[i].name);
                    scanStation(stations[i]);
                }
                break;
            case 2:
                if (collectedCrystals < MAX_CRYSTALS) {
                    Alien alienEncounter = aliens[rand() % MAX_CRYSTALS];
                    printf("You have encountered an alien named %s!\n", alienEncounter.name);
                    if (negotiate(stations[rand() % MAX_STATIONS], alienEncounter)) {
                        collectedCrystals++;
                        printf("You've successfully negotiated and collected an energy crystal!\n");
                    } else {
                        playerEnergy -= 20;
                        printf("Negotiation failed! You've lost some energy.\n");
                    }
                } else {
                    printf("You've already collected maximum crystals.\n");
                }
                break;
            case 3:
                printStatus(playerEnergy, collectedCrystals);
                break;
            case 4:
                gameContinue = 0;
                printf("Exiting the game. Farewell, explorer!\n");
                break;
            default:
                printf("Invalid choice! Please try again.\n");
        }

        if (playerEnergy <= 0) {
            printf("You have run out of energy. Game over!\n");
            break;
        }
    }

    return 0;
}

void initializeStations(SpaceStation stations[]) {
    const char* names[] = {"Andromeda Outpost", "Beta-12 Station", "Zeta Colony", "Galactic Nexus", "Dark Nebula", 
                           "Lunar Base", "Aurora Point", "Crypto Haven", "Aether Facility", "Stellar Gate"};

    for (int i = 0; i < MAX_STATIONS; i++) {
        strcpy(stations[i].name, names[i]);
        stations[i].energyCrystals = rand() % 3;  // Random crystals between 0 and 2
    }
}

void initializeAliens(Alien aliens[]) {
    const char* names[] = {"Xylox", "Zyra", "Flarn", "Gryll", "Quark"};

    for (int i = 0; i < MAX_CRYSTALS; i++) {
        strcpy(aliens[i].name, names[i]);
        aliens[i].crystals = rand() % 3;  // Random crystals between 0 and 2
    }
}

void scanStation(SpaceStation station) {
    printf("Energy Crystals Available: %d\n", station.energyCrystals);
}

int negotiate(SpaceStation station, Alien alien) {
    int success = rand() % 2; // Randomly successful negotiation: 0 = fail, 1 = success
    return success;
}

void printStatus(int playerEnergy, int collectedCrystals) {
    printf("Player Energy: %d\n", playerEnergy);
    printf("Collected Energy Crystals: %d\n", collectedCrystals);
}

void clearBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}