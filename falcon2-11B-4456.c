//Falcon2-11B DATASET v1.0 Category: Procedural Space Adventure ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

int main() {
    srand(time(0));

    char* shipName = "Starship Voyager";
    char* planetName = "Planet X";
    char* alienName = "Alien X";

    int distance = rand() % 100 + 1;
    int cargoCapacity = 100;
    int cargoWeight = rand() % 100 + 1;
    int fuelCapacity = 100;
    int fuelLevel = 100;
    int damageLevel = 0;

    int warpSpeed = 10;
    int warpFuelConsumption = 5;
    int warpDistance = 100;
    int warpSpeedUp = 2;

    printf("Welcome to the Procedural Space Adventure!\n");
    printf("===============================\n");

    printf("Ship Name: %s\n", shipName);
    printf("Planet Name: %s\n", planetName);
    printf("Alien Name: %s\n", alienName);

    printf("Distance to Planet X: %d\n", distance);
    printf("Cargo Capacity: %d\n", cargoCapacity);
    printf("Cargo Weight: %d\n", cargoWeight);
    printf("Fuel Capacity: %d\n", fuelCapacity);
    printf("Fuel Level: %d\n", fuelLevel);
    printf("Damage Level: %d\n", damageLevel);

    printf("Warp Speed: %d\n", warpSpeed);
    printf("Warp Fuel Consumption: %d\n", warpFuelConsumption);
    printf("Warp Distance: %d\n", warpDistance);
    printf("Warp Speed Up: %d\n", warpSpeedUp);

    printf("\n===============================\n");

    while (distance > 0 && cargoWeight < cargoCapacity && fuelLevel > 0 && damageLevel < 100) {
        printf("Traveling to Planet X...\n");

        printf("Fuel Level: %d\n", fuelLevel);

        if (fuelLevel < warpFuelConsumption) {
            printf("Fuel Level is too low for warp speed. Traveling at sublight speed...\n");
            distance -= warpDistance;
            fuelLevel -= warpFuelConsumption;
        } else {
            printf("Warping to Planet X...\n");
            warpSpeed += warpSpeedUp;
            fuelLevel -= warpFuelConsumption;
            distance -= warpDistance;
        }

        printf("Fuel Level: %d\n", fuelLevel);
        printf("Distance to Planet X: %d\n", distance);

        if (distance <= 0 && cargoWeight < cargoCapacity && fuelLevel > 0 && damageLevel < 100) {
            printf("Arrived at Planet X!\n");

            if (cargoWeight > 0) {
                printf("Unloading cargo...\n");
                cargoWeight -= 10;
                distance -= 10;
                fuelLevel -= 10;
            }

            printf("Fuel Level: %d\n", fuelLevel);
            printf("Distance to Planet X: %d\n", distance);

            if (distance <= 0 && cargoWeight < cargoCapacity && fuelLevel > 0 && damageLevel < 100) {
                printf("Returning to Earth...\n");

                if (fuelLevel < warpFuelConsumption) {
                    printf("Fuel Level is too low for warp speed. Traveling at sublight speed...\n");
                    distance -= warpDistance;
                    fuelLevel -= warpFuelConsumption;
                } else {
                    printf("Warping to Earth...\n");
                    warpSpeed += warpSpeedUp;
                    fuelLevel -= warpFuelConsumption;
                    distance -= warpDistance;
                }

                printf("Fuel Level: %d\n", fuelLevel);
                printf("Distance to Earth: %d\n", distance);
            }
        }
    }

    printf("Game Over!\n");

    return 0;
}