//Falcon2-11B DATASET v1.0 Category: Procedural Space Adventure ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROCKETS 1000
#define MAX_STARS 1000

typedef struct {
    int x;
    int y;
    int dx;
    int dy;
    int health;
    int fuel;
} Rocket;

typedef struct {
    int x;
    int y;
} Star;

Rocket rockets[MAX_ROCKETS];
Star stars[MAX_STARS];

int main() {
    srand(time(NULL));

    // Initialize the rocket and star arrays
    for (int i = 0; i < MAX_ROCKETS; i++) {
        rockets[i].x = rand() % 1000;
        rockets[i].y = rand() % 1000;
        rockets[i].dx = rand() % 3 - 1;
        rockets[i].dy = rand() % 3 - 1;
        rockets[i].health = rand() % 100 + 1;
        rockets[i].fuel = rand() % 100 + 1;
    }

    for (int i = 0; i < MAX_STARS; i++) {
        stars[i].x = rand() % 1000;
        stars[i].y = rand() % 1000;
    }

    // Main loop
    while (1) {
        // Update the rocket positions
        for (int i = 0; i < MAX_ROCKETS; i++) {
            rockets[i].x += rockets[i].dx;
            rockets[i].y += rockets[i].dy;

            if (rockets[i].x < 0 || rockets[i].x > 1000 || rockets[i].y < 0 || rockets[i].y > 1000) {
                printf("Rocket %d crashed into a star!\n", i + 1);
                break;
            }

            // Check if the rocket has enough fuel to move
            if (rockets[i].fuel == 0) {
                printf("Rocket %d ran out of fuel and crashed into a star!\n", i + 1);
                break;
            }

            // Update the rocket's health
            rockets[i].health -= 1;
            if (rockets[i].health < 0) {
                printf("Rocket %d was destroyed by a star!\n", i + 1);
                break;
            }
        }

        // Update the star positions
        for (int i = 0; i < MAX_STARS; i++) {
            stars[i].x += rand() % 3 - 1;
            stars[i].y += rand() % 3 - 1;

            if (stars[i].x < 0 || stars[i].x > 1000 || stars[i].y < 0 || stars[i].y > 1000) {
                printf("Star %d was destroyed by a collision!\n", i + 1);
                break;
            }
        }
    }

    return 0;
}