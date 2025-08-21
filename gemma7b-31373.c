//Gemma-7B DATASET v1.0 Category: Procedural Space Adventure ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>

// Declare variables for spaceship attributes
int hull_strength = 100;
int fuel_level = 50;
int weapons_charge = 20;

// Declare variables for asteroid attributes
int asteroid_size = 10;
double asteroid_speed = 2.5;
int asteroid_distance = 10000;

// Function to simulate asteroid impact
void asteroid_impact()
{
    // Reduce hull strength
    hull_strength -= asteroid_size;

    // If hull strength is zero, ship is destroyed
    if (hull_strength == 0)
    {
        printf("Your ship has been destroyed!\n");
        exit(1);
    }

    // Damage weapons and fuel
    weapons_charge -= asteroid_size;
    fuel_level -= asteroid_size * 2;
}

// Function to simulate space travel
void space_travel()
{
    // Increase distance
    asteroid_distance += asteroid_speed * 0.1;

    // If distance is greater than 10000, asteroid resets
    if (asteroid_distance > 10000)
    {
        asteroid_distance = 10000;
        asteroid_size++;
    }
}

// Main game loop
int main()
{
    // Loop until the ship is destroyed or the player chooses to quit
    while (hull_strength > 0)
    {
        // Display ship status
        printf("Hull strength: %d\n", hull_strength);
        printf("Fuel level: %d%\n", fuel_level);
        printf("Weapons charge: %d%\n", weapons_charge);

        // Simulate space travel
        space_travel();

        // Simulate asteroid impact
        asteroid_impact();

        // Check if player wants to quit
        int quit = rand() % 2;
        if (quit == 0)
        {
            printf("You have chosen to quit.\n");
            exit(1);
        }
    }

    return 0;
}