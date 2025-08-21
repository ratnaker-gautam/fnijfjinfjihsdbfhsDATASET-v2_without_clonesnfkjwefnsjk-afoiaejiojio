//GPT-4o-mini DATASET v1.0 Category: Bitwise operations ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>

// Galactic Bit Manipulator - A futuristic program that utilizes bitwise operations
// to manage the communication protocols of distant starships.

#define MAX_SHIPS 16

// Structure to hold information about each starship
typedef struct {
    unsigned int id;
    unsigned int status; // 0: inactive, 1: active
    unsigned int shields; // 0-255
    unsigned int weapons; // 0-255
    unsigned int hullIntegrity; // 0-255
} Starship;

// Bitmask represents various functionalities
#define SHIELD_UP       0x01 // 00000001
#define WEAPON_ARMED    0x02 // 00000010
#define HULL_READY      0x04 // 00000100
#define COMM_ACTIVE     0x08 // 00001000

void initializeStarship(Starship *ship, unsigned int id) {
    ship->id = id;
    ship->status = 0; // Initially inactive
    ship->shields = 0; // Shields down
    ship->weapons = 0; // No weapons armed
    ship->hullIntegrity = 255; // Full integrity
}

void activateStarship(Starship *ship) {
    ship->status |= 1; // Set the status to active (bitwise OR)
}

void deactivateStarship(Starship *ship) {
    ship->status &= ~1; // Clear the status to inactive (bitwise AND with NOT)
}

void raiseShields(Starship *ship) {
    ship->shields = 255; // Max shields
    ship->status |= SHIELD_UP; // Set shield up status
}

void lowerShields(Starship *ship) {
    ship->shields = 0; // No shields
    ship->status &= ~SHIELD_UP; // Clear shield up status
}

void armWeapons(Starship *ship) {
    ship->weapons = 255; // Fully armed
    ship->status |= WEAPON_ARMED; // Set weapon armed status
}

void disarmWeapons(Starship *ship) {
    ship->weapons = 0; // Disarmed
    ship->status &= ~WEAPON_ARMED; // Clear weapon armed status
}

void checkHullIntegrity(Starship *ship) {
    if (ship->hullIntegrity < 100) {
        printf("Warning! Hull integrity of ship ID %u is critically low!\n", ship->id);
    }
}

void reportStatus(const Starship *ship) {
    printf("Status Report for Starship ID: %u\n", ship->id);
    printf("Status: %s\n", ship->status & 1 ? "Active" : "Inactive");
    printf("Shields: %u\n", ship->shields);
    printf("Weapons: %u\n", ship->weapons);
    printf("Hull Integrity: %u\n", ship->hullIntegrity);
    printf("Shield Status: %s\n", ship->status & SHIELD_UP ? "Up" : "Down");
    printf("Weapon Status: %s\n", ship->status & WEAPON_ARMED ? "Armed" : "Disarmed");
    printf("Communications: %s\n\n", ship->status & COMM_ACTIVE ? "Active" : "Inactive");
}

// Simulate fleet operations
void simulateFleetOperations(Starship fleet[], int fleetSize) {
    for (int i = 0; i < fleetSize; i++) {
        activateStarship(&fleet[i]);
        raiseShields(&fleet[i]);
        armWeapons(&fleet[i]);

        checkHullIntegrity(&fleet[i]);
        reportStatus(&fleet[i]);

        // Burst of damage simulated to the hull
        fleet[i].hullIntegrity -= rand() % 50;
        checkHullIntegrity(&fleet[i]);

        // Deactivate weapons for safety
        disarmWeapons(&fleet[i]);
        lowerShields(&fleet[i]);
        deactivateStarship(&fleet[i]);
    }
}

int main() {
    srand(42); // Seed for reproducibility of random numbers

    Starship fleet[MAX_SHIPS];

    // Initializing the intergalactic fleet
    for (unsigned int i = 0; i < MAX_SHIPS; i++) {
        initializeStarship(&fleet[i], i + 1);
    }

    // Simulate operations within the fleet
    simulateFleetOperations(fleet, MAX_SHIPS);

    return 0;
}