//GPT-4o-mini DATASET v1.0 Category: Procedural Space Adventure ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_STATIONS 5
#define MAX_ALIENS 3
#define MAX_TREASURES 3

typedef struct {
    char name[20];
    int friendliness;
    char treasure[MAX_TREASURES][20];
} Alien;

typedef struct {
    char name[20];
    Alien aliens[MAX_ALIENS];
    int numAliens;
    char treasure[20];
} SpaceStation;

void initializeAlien(Alien *alien, const char *name, int friendliness, const char *treasure) {
    snprintf(alien->name, sizeof(alien->name), "%s", name);
    alien->friendliness = friendliness;
    snprintf(alien->treasure[0], sizeof(alien->treasure[0]), "%s", treasure);
}

void initializeSpaceStation(SpaceStation *station, const char *name, const char *treasure) {
    snprintf(station->name, sizeof(station->name), "%s", name);
    station->numAliens = 0;
    snprintf(station->treasure, sizeof(station->treasure), "%s", treasure);
}

void addAlienToStation(SpaceStation *station, Alien alien) {
    if (station->numAliens < MAX_ALIENS) {
        station->aliens[station->numAliens++] = alien;
    }
}

void exploreSpaceStation(SpaceStation station) {
    printf("\nYou have arrived at %s!\n", station.name);
    printf("Treasure found: %s\n", station.treasure);
    
    if (station.numAliens > 0) {
        for (int i = 0; i < station.numAliens; i++) {
            printf("Encountered alien: %s with friendliness %d\n", station.aliens[i].name, station.aliens[i].friendliness);
            printf("They offer you a treasure: %s\n", station.aliens[i].treasure[0]);
        }
    } else {
        printf("This station seems deserted, no aliens in sight.\n");
    }
}

int main() {
    srand(time(NULL)); // Random seed for alien randomization
    
    SpaceStation stations[MAX_STATIONS];
    initializeSpaceStation(&stations[0], "Galactic Gateway", "Ancient Star Map");
    initializeSpaceStation(&stations[1], "Nebula Haven", "Crystalline Artifact");
    initializeSpaceStation(&stations[2], "Asteroid Base", "Dark Matter Core");
    initializeSpaceStation(&stations[3], "Quantum Refuge", "Quantum Crystal");
    initializeSpaceStation(&stations[4], "Cosmic Crossroads", "Meteor Shard");
    
    Alien alien1, alien2, alien3;
    initializeAlien(&alien1, "Zarnox", rand() % 11, "Star Dust");
    initializeAlien(&alien2, "Glivon", rand() % 11, "Energy Cell");
    initializeAlien(&alien3, "Xylat", rand() % 11, "Alien Gemstone");

    addAlienToStation(&stations[1], alien1);
    addAlienToStation(&stations[0], alien2);
    addAlienToStation(&stations[0], alien3);
    
    int choice;
    do {
        printf("\n=== Space Adventure ===\n");
        printf("Choose a space station to explore:\n");
        for (int i = 0; i < MAX_STATIONS; i++) {
            printf("%d: %s\n", i + 1, stations[i].name);
        }
        printf("%d: Exit\n", MAX_STATIONS + 1);
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        if (choice >= 1 && choice <= MAX_STATIONS) {
            exploreSpaceStation(stations[choice - 1]);
        } else if (choice == MAX_STATIONS + 1) {
            printf("Exiting the adventure. Safe travels, explorer!\n");
        } else {
            printf("Invalid choice. Please select a valid station.\n");
        }
        
    } while (choice != MAX_STATIONS + 1);

    return 0;
}