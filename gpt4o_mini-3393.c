//GPT-4o-mini DATASET v1.0 Category: Procedural Space Adventure ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SHIPS 5
#define MAX_NAME_LENGTH 20
#define MAX_PLANETS 3
#define MAX_MESSAGES 5

typedef struct {
    char name[MAX_NAME_LENGTH];
    int health;
    int fuel;
    int cargo;
    int position;
} Ship;

typedef struct {
    char name[MAX_NAME_LENGTH];
    int resources;
} Planet;

typedef struct {
    char message[MAX_MESSAGES][100];
    int message_count;
} Log;

void initializeShips(Ship ships[], int count);
void initializePlanets(Planet planets[], int count);
void displayStatus(Ship ship);
void travel(Ship *ship, Planet planets[], int planetCount);
void trade(Ship *ship, Planet *planet);
void displayLog(Log *log);
void addLog(Log *log, const char *message);

int main() {
    Ship ships[MAX_SHIPS];
    Planet planets[MAX_PLANETS];
    Log log;
    log.message_count = 0;

    initializeShips(ships, MAX_SHIPS);
    initializePlanets(planets, MAX_PLANETS);

    int currentShipIndex = 0;

    printf("Welcome to Space Adventure!\n");
    
    while (1) {
        int choice;

        printf("\nCurrent Ship Status:\n");
        displayStatus(ships[currentShipIndex]);
        
        printf("\nWhat would you like to do?\n");
        printf("1. Travel to a planet\n");
        printf("2. Trade resources\n");
        printf("3. View logs\n");
        printf("4. Switch ships\n");
        printf("5. Exit Adventure\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                travel(&ships[currentShipIndex], planets, MAX_PLANETS);
                break;
            case 2:
                trade(&ships[currentShipIndex], &planets[ships[currentShipIndex].position]);
                break;
            case 3:
                displayLog(&log);
                break;
            case 4:
                currentShipIndex = (currentShipIndex + 1) % MAX_SHIPS;
                break;
            case 5:
                printf("Exiting Adventure. Safe travels, Captain!\n");
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}

void initializeShips(Ship ships[], int count) {
    const char *names[] = {"Eagle", "Falcon", "Hawk", "Raven", "Vulture"};

    for (int i = 0; i < count; i++) {
        strcpy(ships[i].name, names[i]);
        ships[i].health = 100;
        ships[i].fuel = 100;
        ships[i].cargo = 0;
        ships[i].position = 0;  // Starting at the first planet
    }
}

void initializePlanets(Planet planets[], int count) {
    const char *names[] = {"Earth", "Mars", "Jupiter"};
    const int resources[] = {500, 300, 1000};

    for (int i = 0; i < count; i++) {
        strcpy(planets[i].name, names[i]);
        planets[i].resources = resources[i];
    }
}

void displayStatus(Ship ship) {
    printf("Ship Name: %s\n", ship.name);
    printf("Health: %d\n", ship.health);
    printf("Fuel: %d\n", ship.fuel);
    printf("Cargo: %d\n", ship.cargo);
}

void travel(Ship *ship, Planet planets[], int planetCount) {
    if (ship->fuel <= 0) {
        printf("Not enough fuel to travel!\n");
        return;
    }
    printf("Traveling to %s...\n", planets[ship->position].name);
    ship->fuel -= 20;  // fuel cost for traveling
    ship->position = (ship->position + 1) % planetCount; // Cycle through planets
    printf("Arrived at %s!\n", planets[ship->position].name);
}

void trade(Ship *ship, Planet *planet) {
    printf("Trading at %s...\n", planet->name);
    if (planet->resources > 0) {
        int tradeAmount = rand() % 50 + 1; // Random trade amount between 1 and 50
        if (ship->cargo + tradeAmount <= 100) { // Check cargo limit
            ship->cargo += tradeAmount;
            planet->resources -= tradeAmount;
            printf("Traded %d resources. Current cargo: %d\n", tradeAmount, ship->cargo);
        } else {
            printf("Not enough cargo space to trade that amount!\n");
        }
    } else {
        printf("No resources available for trade on %s.\n", planet->name);
    }
}

void displayLog(Log *log) {
    printf("Log Messages:\n");
    for (int i = 0; i < log->message_count; i++) {
        printf("%d: %s\n", i + 1, log->message[i]);
    }
}

void addLog(Log *log, const char *message) {
    if (log->message_count < MAX_MESSAGES) {
        strcpy(log->message[log->message_count], message);
        log->message_count++;
    } else {
        printf("Log is full, unable to add new message.\n");
    }
}