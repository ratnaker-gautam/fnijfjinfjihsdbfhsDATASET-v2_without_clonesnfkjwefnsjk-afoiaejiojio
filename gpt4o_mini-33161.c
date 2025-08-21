//GPT-4o-mini DATASET v1.0 Category: Procedural Space Adventure ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PLANETS 5
#define MAX_SHIPS 10
#define MAX_NAME_LENGTH 30
#define MAX_STATUS_LENGTH 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    char status[MAX_STATUS_LENGTH];
    int fuel;
    int cargo;
} Ship;

typedef struct {
    char name[MAX_NAME_LENGTH];
    int distance; // Distance from the current position
} Planet;

void initializeShips(Ship ships[], int count);
void initializePlanets(Planet planets[], int count);
void travel(Ship* ship, Planet* planet);
void displayStatus(Ship* ship);
void displayPlanets(Planet planets[], int count);
int isInt(char *input);
void playGame();

int main() {
    srand(time(NULL)); // Seed for random number generation
    playGame();
    return 0;
}

void playGame() {
    Ship ships[MAX_SHIPS];
    Planet planets[MAX_PLANETS];
    int currentShipIndex = 0;
    int userChoice;

    initializeShips(ships, MAX_SHIPS);
    initializePlanets(planets, MAX_PLANETS);

    printf("Welcome to the Space Adventure!\n");

    while (1) {
        printf("\nSelect your ship:\n");
        for (int i = 0; i < MAX_SHIPS; i++) {
            printf("%d. %s - Status: %s | Fuel: %d | Cargo: %d\n", 
                i + 1, ships[i].name, ships[i].status, ships[i].fuel, ships[i].cargo);
        }
        printf("Enter the ship number you want to select (0 to exit): ");
        char input[10];
        fgets(input, sizeof(input), stdin);
        
        if (!isInt(input)) {
            printf("Invalid input. Please enter a number.\n");
            continue;
        }
        
        userChoice = atoi(input);
        
        if (userChoice == 0) {
            printf("Exiting the game. Goodbye!\n");
            break;
        } else if (userChoice < 1 || userChoice > MAX_SHIPS) {
            printf("Invalid choice. Please try again.\n");
            continue;
        }

        currentShipIndex = userChoice - 1;
        displayStatus(&ships[currentShipIndex]);

        displayPlanets(planets, MAX_PLANETS);
        printf("Select a planet to travel to (1-%d, 0 to go back): ", MAX_PLANETS);
        
        fgets(input, sizeof(input), stdin);
        
        if (!isInt(input)) {
            printf("Invalid input. Please enter a number.\n");
            continue;
        }

        userChoice = atoi(input);

        if (userChoice == 0) {
            continue;
        } else if (userChoice < 1 || userChoice > MAX_PLANETS) {
            printf("Invalid choice. Please try again.\n");
            continue;
        }

        travel(&ships[currentShipIndex], &planets[userChoice - 1]);
    }
}

void initializeShips(Ship ships[], int count) {
    const char *names[] = {"USS Enterprise", "Millennium Falcon", "Galactic Cruiser", 
                           "Orbital Destroyer", "Mars Explorer", "Starship Voyager", 
                           "Warp Speed", "Intergalactic Traveler", "Andromeda", 
                           "Nebula Runner"};

    for (int i = 0; i < count; i++) {
        strncpy(ships[i].name, names[i], MAX_NAME_LENGTH);
        strncpy(ships[i].status, "Ready for launch", MAX_STATUS_LENGTH);
        ships[i].fuel = rand() % 100 + 1; // Random fuel between 1 and 100
        ships[i].cargo = rand() % 50; // Random cargo between 0 and 50
    }
}

void initializePlanets(Planet planets[], int count) {
    const char *names[] = {"Earth", "Mars", "Jupiter", "Saturn", "Venus"};

    for (int i = 0; i < count; i++) {
        strncpy(planets[i].name, names[i], MAX_NAME_LENGTH);
        planets[i].distance = rand() % 100 + 1; // Random distance between 1 and 100
    }
}

void travel(Ship* ship, Planet* planet) {
    if (ship->fuel < planet->distance) {
        printf("Not enough fuel to reach %s. Please refuel or choose a closer planet.\n", planet->name);
    } else {
        ship->fuel -= planet->distance;
        printf("Traveling to %s... Arrival successful! Remaining fuel: %d\n", planet->name, ship->fuel);
    }
}

void displayStatus(Ship* ship) {
    printf("\nShip Status:\nName: %s\nStatus: %s\nFuel: %d\nCargo: %d\n",
           ship->name, ship->status, ship->fuel, ship->cargo);
}

void displayPlanets(Planet planets[], int count) {
    printf("\nAvailable Planets:\n");
    for (int i = 0; i < count; i++) {
        printf("%d. %s - Distance: %d\n", 
               i + 1, planets[i].name, planets[i].distance);
    }
}

int isInt(char *input) {
    char *endptr;
    strtol(input, &endptr, 10);
    return *endptr == '\n' || *endptr == '\0';
}