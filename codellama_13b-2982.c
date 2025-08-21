//Code Llama-13B DATASET v1.0 Category: Procedural Space Adventure ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>

#define MAX_PLANETS 10
#define MAX_SPACESHIPS 5

typedef struct {
    int x;
    int y;
    int z;
} Coordinates;

typedef struct {
    int fuel;
    int cargo;
    int crew;
    Coordinates position;
} Spaceship;

typedef struct {
    int size;
    int fuel;
    int cargo;
    int crew;
    Coordinates position;
} Planet;

int main() {
    Spaceship spaceships[MAX_SPACESHIPS];
    Planet planets[MAX_PLANETS];

    // Initialize the spaceships
    for (int i = 0; i < MAX_SPACESHIPS; i++) {
        spaceships[i].fuel = 100;
        spaceships[i].cargo = 100;
        spaceships[i].crew = 5;
        spaceships[i].position.x = 0;
        spaceships[i].position.y = 0;
        spaceships[i].position.z = 0;
    }

    // Initialize the planets
    for (int i = 0; i < MAX_PLANETS; i++) {
        planets[i].size = 10;
        planets[i].fuel = 100;
        planets[i].cargo = 100;
        planets[i].crew = 5;
        planets[i].position.x = 0;
        planets[i].position.y = 0;
        planets[i].position.z = 0;
    }

    // Main game loop
    while (1) {
        // Get user input
        char input[100];
        fgets(input, 100, stdin);

        // Parse the input
        int spaceship_index = atoi(input);
        int planet_index = atoi(input + 1);

        // Move the spaceship to the planet
        spaceships[spaceship_index].position.x = planets[planet_index].position.x;
        spaceships[spaceship_index].position.y = planets[planet_index].position.y;
        spaceships[spaceship_index].position.z = planets[planet_index].position.z;

        // Update the fuel and cargo levels
        spaceships[spaceship_index].fuel -= 10;
        spaceships[spaceship_index].cargo += 10;

        // Update the crew
        if (spaceships[spaceship_index].crew < 5) {
            spaceships[spaceship_index].crew++;
        }

        // Print the updated spaceship information
        printf("Spaceship %d\n", spaceship_index);
        printf("Fuel: %d\n", spaceships[spaceship_index].fuel);
        printf("Cargo: %d\n", spaceships[spaceship_index].cargo);
        printf("Crew: %d\n", spaceships[spaceship_index].crew);
        printf("Position: (%d, %d, %d)\n", spaceships[spaceship_index].position.x, spaceships[spaceship_index].position.y, spaceships[spaceship_index].position.z);

        // Print the updated planet information
        printf("Planet %d\n", planet_index);
        printf("Size: %d\n", planets[planet_index].size);
        printf("Fuel: %d\n", planets[planet_index].fuel);
        printf("Cargo: %d\n", planets[planet_index].cargo);
        printf("Crew: %d\n", planets[planet_index].crew);
        printf("Position: (%d, %d, %d)\n", planets[planet_index].position.x, planets[planet_index].position.y, planets[planet_index].position.z);
    }

    return 0;
}