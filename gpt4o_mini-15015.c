//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define PI 3.14159265
#define NUM_PLANETS 8

typedef struct {
    char name[20];
    double mass;         // in kg
    double distance;     // in million km
    double angle;        // current angle in degrees
    double speed;        // angular speed in degrees per year
} Planet;

void initializePlanets(Planet planets[]);
void updatePositions(Planet planets[], double time_years);
void printPositions(Planet planets[]);
void delay(int milliseconds);

int main() {
    Planet planets[NUM_PLANETS];
    initializePlanets(planets);

    while (1) {
        double time_frame = 1.0;  // 1 year simulation step
        updatePositions(planets, time_frame);
        printPositions(planets);
        delay(500);  // wait for half a second
    }

    return 0;
}

void initializePlanets(Planet planets[]) {
    // Initialize the planets
    sprintf(planets[0].name, "Mercury");
    planets[0].mass = 3.3e23;
    planets[0].distance = 57.9;
    planets[0].angle = 0;
    planets[0].speed = 4.74;

    sprintf(planets[1].name, "Venus");
    planets[1].mass = 4.87e24;
    planets[1].distance = 108.2;
    planets[1].angle = 0;
    planets[1].speed = 1.98;

    sprintf(planets[2].name, "Earth");
    planets[2].mass = 5.97e24;
    planets[2].distance = 149.6;
    planets[2].angle = 0;
    planets[2].speed = 1.0;

    sprintf(planets[3].name, "Mars");
    planets[3].mass = 6.42e23;
    planets[3].distance = 227.9;
    planets[3].angle = 0;
    planets[3].speed = 0.53;

    sprintf(planets[4].name, "Jupiter");
    planets[4].mass = 1.90e27;
    planets[4].distance = 778.5;
    planets[4].angle = 0;
    planets[4].speed = 0.08;

    sprintf(planets[5].name, "Saturn");
    planets[5].mass = 5.68e26;
    planets[5].distance = 1433.5;
    planets[5].angle = 0;
    planets[5].speed = 0.03;

    sprintf(planets[6].name, "Uranus");
    planets[6].mass = 8.68e25;
    planets[6].distance = 2872.5;
    planets[6].angle = 0;
    planets[6].speed = 0.013;

    sprintf(planets[7].name, "Neptune");
    planets[7].mass = 1.02e26;
    planets[7].distance = 4495.1;
    planets[7].angle = 0;
    planets[7].speed = 0.006;
}

void updatePositions(Planet planets[], double time_years) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].angle += planets[i].speed * time_years;
        if (planets[i].angle >= 360) {
            planets[i].angle -= 360;
        }
    }
}

void printPositions(Planet planets[]) {
    printf("\nCurrent Positions of the Planets:\n");
    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("%s is at %.2f degrees, %.2f million km from the Sun\n",
               planets[i].name, planets[i].angle, planets[i].distance);
    }
    printf("\n");
}

void delay(int milliseconds) {
    usleep(milliseconds * 1000);  // microseconds
}