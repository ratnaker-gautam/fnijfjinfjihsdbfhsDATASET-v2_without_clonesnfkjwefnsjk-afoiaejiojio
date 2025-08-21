//Falcon2-11B DATASET v1.0 Category: Simulation of the Solar System ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

//Constants
const double PI = 3.14159265359;
const double AU = 149597870.7; //Astronomical Unit
const int numStars = 8;
const int numPlanets = 8;
const int numSatellites = 4;

//Function prototypes
void initSolarSystem(void);
void moveSolarSystem(void);
void drawSolarSystem(void);
void simulateYear(void);

int main(void)
{
    printf("Welcome to the mind-bending Solar System Simulator!\n");
    initSolarSystem();
    while(1)
    {
        moveSolarSystem();
        simulateYear();
        drawSolarSystem();
    }
    return 0;
}

void initSolarSystem(void)
{
    printf("Initializing Solar System...\n");
    for(int i = 0; i < numPlanets; i++)
    {
        int j = i + 1;
        int radius = (rand() % 1000) + 1;
        double x, y, z;
        x = radius * (rand() % 100) / 100.0;
        y = radius * (rand() % 100) / 100.0;
        z = radius * (rand() % 100) / 100.0;
        double mass = (rand() % 10000) + 1;
        printf("Planet %d: (%f, %f, %f) with mass %f\n", i, x, y, z, mass);
    }
    printf("Solar System initialized!\n");
}

void moveSolarSystem(void)
{
    printf("Moving Solar System...\n");
    for(int i = 0; i < numPlanets; i++)
    {
        int j = i + 1;
        double x, y, z;
        x = (rand() % 100) / 100.0;
        y = (rand() % 100) / 100.0;
        z = (rand() % 100) / 100.0;
        double mass = (rand() % 10000) + 1;
        printf("Planet %d: (%f, %f, %f) with mass %f\n", i, x, y, z, mass);
    }
    printf("Solar System moved!\n");
}

void drawSolarSystem(void)
{
    printf("Drawing Solar System...\n");
    for(int i = 0; i < numPlanets; i++)
    {
        int j = i + 1;
        int radius = (rand() % 1000) + 1;
        double x, y, z;
        x = radius * (rand() % 100) / 100.0;
        y = radius * (rand() % 100) / 100.0;
        z = radius * (rand() % 100) / 100.0;
        double mass = (rand() % 10000) + 1;
        printf("Planet %d: (%f, %f, %f) with mass %f\n", i, x, y, z, mass);
    }
    printf("Solar System drawn!\n");
}

void simulateYear(void)
{
    printf("Simulating a year...\n");
    for(int i = 0; i < numPlanets; i++)
    {
        int j = i + 1;
        double x, y, z;
        x = (rand() % 100) / 100.0;
        y = (rand() % 100) / 100.0;
        z = (rand() % 100) / 100.0;
        double mass = (rand() % 10000) + 1;
        printf("Planet %d: (%f, %f, %f) with mass %f\n", i, x, y, z, mass);
    }
    printf("Year simulated!\n");
}