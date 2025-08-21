//MISTRAL-7B DATASET v1.0 Category: Procedural Space Adventure ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>
#include <math.h>
#define SCREEN_WIDTH 80
#define SCREEN_HEIGHT 25
#define NUM_PLANETS 10
#define SHIP_X 1
#define SHIP_Y 1
#define FUEL_MAX 100
#define FUEL_CONSUMPTION 2

typedef struct {
    int x, y;
    int resources;
} Planet;

typedef struct {
    int x, y;
    int fuel;
} Spaceship;

Planet planets[NUM_PLANETS];
Spaceship player;

void generatePlanets() {
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].x = rand() % (SCREEN_WIDTH - 2) + 1;
        planets[i].y = rand() % (SCREEN_HEIGHT - 2) + 1;
        planets[i].resources = rand() % 50 + 50;
    }
}

void drawPlanets() {
    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("P%d ", i + 1);
        for (int j = 0; j < planets[i].resources / 10; j++)
            printf("#");
        for (int k = planets[i].resources % 10; k < 10; k++)
            printf(".");
        printf("(%d, %d)\n", planets[i].x, planets[i].y);
    }
}

void drawShip() {
    printf("S ");
    for (int i = 0; i < player.fuel / 10; i++)
        printf("#");
    for (int j = player.fuel % 10; j < 10; j++)
        printf(".");
    printf("(%d, %d)\n", player.x, player.y);
}

void moveShip(int dx, int dy) {
    player.x += dx;
    player.y += dy;

    player.fuel -= FUEL_CONSUMPTION;

    if (player.x < 1 || player.x > SCREEN_WIDTH - 2 || player.y < 1 || player.y > SCREEN_HEIGHT - 2) {
        printf("Game Over\n");
        exit(EXIT_SUCCESS);
    }

    for (int i = 0; i < NUM_PLANETS; i++) {
        if (abs(planets[i].x - player.x) < 2 && abs(planets[i].y - player.y) < 2) {
            player.fuel += planets[i].resources;
            planets[i].resources = 0;
        }
    }
}

int main() {
    srand(time(NULL));

    generatePlanets();

    player.x = SHIP_X;
    player.y = SHIP_Y;
    player.fuel = FUEL_MAX;

    while (true) {
        system("clear");

        drawPlanets();
        drawShip();

        int dx, dy;
        scanf("%d%d", &dx, &dy);

        moveShip(dx, dy);
    }

    return EXIT_SUCCESS;
}