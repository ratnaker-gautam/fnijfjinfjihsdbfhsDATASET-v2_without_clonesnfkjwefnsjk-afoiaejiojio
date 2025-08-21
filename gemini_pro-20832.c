//GEMINI-pro DATASET v1.0 Category: Procedural Space Adventure ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int x, y;
} Point;

typedef struct {
    Point pos;
    int energy;
    int health;
} Ship;

typedef struct {
    Point pos;
    int size;
} Planet;

void init_ship(Ship *ship) {
    ship->pos.x = rand() % 100;
    ship->pos.y = rand() % 100;
    ship->energy = 100;
    ship->health = 100;
}

void init_planet(Planet *planet) {
    planet->pos.x = rand() % 100;
    planet->pos.y = rand() % 100;
    planet->size = rand() % 10;
}

void update_ship(Ship *ship) {
    // Move the ship
    ship->pos.x += rand() % 10;
    ship->pos.y += rand() % 10;

    // Consume energy
    ship->energy -= 1;

    // Regenerate health
    ship->health += 1;
}

int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Create a new ship
    Ship ship;
    init_ship(&ship);

    // Create a new planet
    Planet planet;
    init_planet(&planet);

    // Game loop
    while (ship.energy > 0 && ship.health > 0) {
        // Update the ship
        update_ship(&ship);

        // Check if the ship has collided with the planet
        if (ship.pos.x >= planet.pos.x - planet.size && ship.pos.x <= planet.pos.x + planet.size &&
            ship.pos.y >= planet.pos.y - planet.size && ship.pos.y <= planet.pos.y + planet.size) {
            // The ship has collided with the planet. Game over.
            printf("Game over! You crashed into the planet.\n");
            break;
        }

        // Print the game state
        printf("Ship position: (%d, %d)\n", ship.pos.x, ship.pos.y);
        printf("Ship energy: %d\n", ship.energy);
        printf("Ship health: %d\n", ship.health);
        printf("Planet position: (%d, %d)\n", planet.pos.x, planet.pos.y);
        printf("Planet size: %d\n", planet.size);
    }

    return 0;
}