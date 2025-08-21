//Gemma-7B DATASET v1.0 Category: Terminal Based Game ; Style: futuristic
// Future Space Combat Simulator

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the ship structure
typedef struct Ship {
    char name[20];
    int health;
    int shields;
    int weapons[3];
    int crew;
} Ship;

// Create a list of ships
Ship ships[5] = {
    {"The Phoenix", 100, 50, {2, 3, 4}, 20},
    {"The Warrior", 80, 40, {1, 2, 3}, 15},
    {"The Shadow", 60, 30, {0, 1, 2}, 10},
    {"The Falcon", 40, 20, {0, 0, 1}, 5},
    {"The Viper", 20, 10, {0, 0, 0}, 2}
};

// Define the battle function
void battle(Ship *ship1, Ship *ship2) {
    // Calculate the damage dealt by each ship's weapons
    int damage1 = ship1->weapons[0] * ship1->crew;
    int damage2 = ship2->weapons[0] * ship2->crew;

    // Subtract the damage from the target ship's health
    ship2->health -= damage1;
    ship1->health -= damage2;

    // Check if the target ship is still alive
    if (ship2->health > 0) {
        printf("The %s has sustained damage. Its health is at %d.\n", ship2->name, ship2->health);
    } else {
        printf("The %s has been destroyed!\n", ship2->name);
    }
}

// Main game loop
int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Choose two ships at random
    Ship *ship1 = &ships[rand() % 5];
    Ship *ship2 = &ships[rand() % 5];

    // Engage in battle
    battle(ship1, ship2);

    // Print the results of the battle
    printf("The battle is complete. The winner is: ");
    if (ship1->health > ship2->health) {
        printf("%s\n", ship1->name);
    } else {
        printf("%s\n", ship2->name);
    }

    return 0;
}