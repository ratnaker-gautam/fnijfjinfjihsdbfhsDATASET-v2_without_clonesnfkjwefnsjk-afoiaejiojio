//Gemma-7B DATASET v1.0 Category: Procedural Space Adventure ; Style: standalone
#include <stdio.h>
#include <stdlib.h>

void main()
{
    // Define the spaceship structure
    struct spaceship
    {
        char name[20];
        int crew_size;
        double fuel_capacity;
        double current_fuel;
    };

    // Create a spaceship
    struct spaceship my_ship;
    strcpy(my_ship.name, "The Falcon");
    my_ship.crew_size = 3;
    my_ship.fuel_capacity = 1000.0;
    my_ship.current_fuel = 500.0;

    // Travel to a distant planet
    printf("Preparing for hyperspace jump...\n");
    sleep(2);
    printf("Initiating warp engine...\n");
    sleep(2);
    printf("Entering hyperspace...\n");
    sleep(2);

    // Explore the planet
    printf("Landing on the surface of %s...\n", "Mars");
    sleep(2);
    printf("Exploring the Martian landscape...\n");
    sleep(2);

    // Return to space
    printf("Preparing for takeoff...\n");
    sleep(2);
    printf("Initiating warp engine...\n");
    sleep(2);
    printf("Entering hyperspace...\n");
    sleep(2);

    // Display the ship's status
    printf("Ship name: %s\n", my_ship.name);
    printf("Crew size: %d\n", my_ship.crew_size);
    printf("Fuel capacity: %.2lf\n", my_ship.fuel_capacity);
    printf("Current fuel: %.2lf\n", my_ship.current_fuel);

    return;
}