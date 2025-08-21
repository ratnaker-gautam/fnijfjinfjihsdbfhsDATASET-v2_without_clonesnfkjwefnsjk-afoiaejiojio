//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define NUM_PLANETS 5
#define TIME_STEP 0.1
#define GRAVITY_CONST 6.67430e-11
#define WIDTH 50
#define HEIGHT 20

typedef struct {
    char name[20];
    double mass; // in kilograms
    double posX; // position X on a 2D plane
    double posY; // position Y on a 2D plane
    double velX; // velocity X
    double velY; // velocity Y
} Planet;

Planet planets[NUM_PLANETS];

void initializePlanets() {
    snprintf(planets[0].name, sizeof(planets[0].name), "Zorblax");
    planets[0].mass = 5.972e24; // mass similar to Earth
    planets[0].posX = 10;
    planets[0].posY = 10;
    planets[0].velX = 0;
    planets[0].velY = 0;

    snprintf(planets[1].name, sizeof(planets[1].name), "Vortexia");
    planets[1].mass = 3.285e23; // mass similar to Mercury
    planets[1].posX = 30;
    planets[1].posY = 15;
    planets[1].velX = 0.1;
    planets[1].velY = 0;

    snprintf(planets[2].name, sizeof(planets[2].name), "Psyclon");
    planets[2].mass = 4.867e24; // mass similar to Venus
    planets[2].posX = 10;
    planets[2].posY = 30;
    planets[2].velX = -0.2;
    planets[2].velY = 0;

    snprintf(planets[3].name, sizeof(planets[3].name), "Crystar");
    planets[3].mass = 7.348e22; // mass similar to Moon
    planets[3].posX = 20;
    planets[3].posY = 5;
    planets[3].velX = 0.0;
    planets[3].velY = 0.2;

    snprintf(planets[4].name, sizeof(planets[4].name), "Nebulon");
    planets[4].mass = 1.989e30; // mass similar to Sun
    planets[4].posX = 25;
    planets[4].posY = 25;
    planets[4].velX = 0.0;
    planets[4].velY = 0.0;
}

void printSpace() {
    char space[HEIGHT][WIDTH];
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            space[i][j] = ' ';
        }
    }
    
    for (int i = 0; i < NUM_PLANETS; i++) {
        int x = (int)(planets[i].posX);
        int y = (int)(planets[i].posY);
        if (x < WIDTH && y < HEIGHT) {
            space[y][x] = planets[i].name[0]; // Represent by first letter of the name
        }
    }
    
    printf("\033[H\033[J"); // Clear console
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", space[i][j]);
        }
        printf("\n");
    }
    fflush(stdout);
}

void updateVelocities() {
    for (int i = 0; i < NUM_PLANETS; i++) {
        for (int j = 0; j < NUM_PLANETS; j++) {
            if (i != j) {
                double deltaX = planets[j].posX - planets[i].posX;
                double deltaY = planets[j].posY - planets[i].posY;
                double distance = sqrt(deltaX * deltaX + deltaY * deltaY);
                double force = (GRAVITY_CONST * planets[i].mass * planets[j].mass) / (distance * distance);
                planets[i].velX += (force / planets[i].mass) * (deltaX / distance) * TIME_STEP;
                planets[i].velY += (force / planets[i].mass) * (deltaY / distance) * TIME_STEP;
            }
        }
    }
}

void updatePositions() {
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].posX += planets[i].velX * TIME_STEP;
        planets[i].posY += planets[i].velY * TIME_STEP;
    }
}

int main() {
    initializePlanets();
    
    while (1) {
        printSpace();
        updateVelocities();
        updatePositions();
        usleep(100000); // Pause for 0.1 seconds
    }
    return 0;
}