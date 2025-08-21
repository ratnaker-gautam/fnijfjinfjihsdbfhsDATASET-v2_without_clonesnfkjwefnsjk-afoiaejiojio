//Gemma-7B DATASET v1.0 Category: Simulation of the Solar System ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define NUM_PLANETS 9

typedef struct Planet {
    char name[20];
    double mass, distance, orbitalSpeed;
    int color;
} Planet;

Planet planets[NUM_PLANETS] = {
    {"Sun", 330000, 0.0, 0.0, 0},
    {"Mercury", 0.05, 5.9e10, 30.0, 1},
    {"Venus", 0.8, 6.2e10, 24.0, 2},
    {"Earth", 1.0, 6.7e10, 16.0, 3},
    {"Mars", 0.1, 6.9e10, 13.0, 4},
    {"Jupiter", 530, 5.2e11, 9.0, 5},
    {"Saturn", 90, 8.2e11, 6.0, 6},
    {"Uranus", 14, 1.5e12, 4.0, 7},
    {"Neptune", 17, 2.2e12, 3.0, 8}
};

void drawPlanets() {
    for (int i = 0; i < NUM_PLANETS; i++) {
        switch (planets[i].color) {
            case 0:
                printf("Draw a yellow circle of radius %f at distance %f from the Sun.\n", planets[i].mass, planets[i].distance);
                break;
            case 1:
                printf("Draw a red circle of radius %f at distance %f from the Sun.\n", planets[i].mass, planets[i].distance);
                break;
            case 2:
                printf("Draw a green circle of radius %f at distance %f from the Sun.\n", planets[i].mass, planets[i].distance);
                break;
            case 3:
                printf("Draw a blue circle of radius %f at distance %f from the Sun.\n", planets[i].mass, planets[i].distance);
                break;
            case 4:
                printf("Draw a maroon circle of radius %f at distance %f from the Sun.\n", planets[i].mass, planets[i].distance);
                break;
            case 5:
                printf("Draw a brown circle of radius %f at distance %f from the Sun.\n", planets[i].mass, planets[i].distance);
                break;
            case 6:
                printf("Draw a purple circle of radius %f at distance %f from the Sun.\n", planets[i].mass, planets[i].distance);
                break;
            case 7:
                printf("Draw a teal circle of radius %f at distance %f from the Sun.\n", planets[i].mass, planets[i].distance);
                break;
            case 8:
                printf("Draw a sky blue circle of radius %f at distance %f from the Sun.\n", planets[i].mass, planets[i].distance);
                break;
        }
    }
}

int main() {
    drawPlanets();
    return 0;
}