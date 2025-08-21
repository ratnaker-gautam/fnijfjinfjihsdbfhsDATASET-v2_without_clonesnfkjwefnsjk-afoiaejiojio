//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <unistd.h>

#define NUM_CELestial_BODIES 8
#define DAY_LENGTH 86400 // seconds in a day

typedef struct {
    char name[20];
    double distance;    // Distance from the Sun in million km
    double size;        // Radius in km
    double orbit_speed; // km/s
    double rotation_speed; // degrees per hour
    int color[3]; // RGB color representation
} CelestialBody;

void initializeCelestialBodies(CelestialBody bodies[]) {
    // Initializing the celestial bodies with fictional values
    snprintf(bodies[0].name, sizeof(bodies[0].name), "Mercury");
    bodies[0].distance = 57.91; bodies[0].size = 2439.7;
    bodies[0].orbit_speed = 47.87; bodies[0].rotation_speed = 6.1; bodies[0].color[0]=169; bodies[0].color[1]=169; bodies[0].color[2]=169;

    snprintf(bodies[1].name, sizeof(bodies[1].name), "Venus");
    bodies[1].distance = 108.21; bodies[1].size = 6051.8;
    bodies[1].orbit_speed = 35.02; bodies[1].rotation_speed = 1.92; bodies[1].color[0]=255; bodies[1].color[1]=205; bodies[1].color[2]=0;

    snprintf(bodies[2].name, sizeof(bodies[2].name), "Earth");
    bodies[2].distance = 149.6; bodies[2].size = 6371.0;
    bodies[2].orbit_speed = 29.78; bodies[2].rotation_speed = 15.0; bodies[2].color[0]=0; bodies[2].color[1]=0; bodies[2].color[2]=255;

    snprintf(bodies[3].name, sizeof(bodies[3].name), "Mars");
    bodies[3].distance = 227.92; bodies[3].size = 3389.5;
    bodies[3].orbit_speed = 24.077; bodies[3].rotation_speed = 10.9; bodies[3].color[0]=255; bodies[3].color[1]=0; bodies[3].color[2]=0;

    snprintf(bodies[4].name, sizeof(bodies[4].name), "Jupiter");
    bodies[4].distance = 778.5; bodies[4].size = 69911.0;
    bodies[4].orbit_speed = 13.07; bodies[4].rotation_speed = 28.6; bodies[4].color[0]=255; bodies[4].color[1]=200; bodies[4].color[2]=0;

    snprintf(bodies[5].name, sizeof(bodies[5].name), "Saturn");
    bodies[5].distance = 1433.5; bodies[5].size = 58232.0;
    bodies[5].orbit_speed = 9.69; bodies[5].rotation_speed = 10.7; bodies[5].color[0]=255; bodies[5].color[1]=215; bodies[5].color[2]=0;

    snprintf(bodies[6].name, sizeof(bodies[6].name), "Uranus");
    bodies[6].distance = 2872.5; bodies[6].size = 25362.0;
    bodies[6].orbit_speed = 6.81; bodies[6].rotation_speed = 15.0; bodies[6].color[0]=102; bodies[6].color[1]=205; bodies[6].color[2]=170;

    snprintf(bodies[7].name, sizeof(bodies[7].name), "Neptune");
    bodies[7].distance = 4495.1; bodies[7].size = 24622.0;
    bodies[7].orbit_speed = 5.43; bodies[7].rotation_speed = 16.1; bodies[7].color[0]=30; bodies[7].color[1]=144; bodies[7].color[2]=255;
}

void displayCelestialBody(CelestialBody body) {
    printf("Celestial Body: %s\n", body.name);
    printf("Distance from Sun: %.2f million km\n", body.distance);
    printf("Size: %.2f km radius\n", body.size);
    printf("Orbital Speed: %.2f km/s\n", body.orbit_speed);
    printf("Rotation Speed: %.2f degrees/hour\n", body.rotation_speed);
    printf("Color (RGB): (%d, %d, %d)\n", body.color[0], body.color[1], body.color[2]);
    printf("---------------------------------\n");
}

void simulateOrbitAndRotation(CelestialBody bodies[]) {
    double time_in_days = 0;
    while (time_in_days < 10) { // Simulate for 10 days
        printf("Day: %.0f\n", time_in_days);
        for(int i = 0; i < NUM_CELestial_BODIES; i++) {
            double rotation_angle = fmod(bodies[i].rotation_speed * time_in_days, 360);
            double orbit_position = fmod((bodies[i].orbit_speed * time_in_days * 3600) / (2 * M_PI * bodies[i].distance * 1000), 1);
            printf("%s is at position %.2f (rotation at angle %.2f degrees)\n", bodies[i].name, orbit_position, rotation_angle);
            usleep(500000); // Sleep for 0.5 seconds for a slow simulation
        }

        // Simulate day cycle
        printf("Day %d complete! The celestial dance continues...\n\n", (int)time_in_days + 1);
        time_in_days += 1;
    }
}

int main() {
    CelestialBody solarSystem[NUM_CELestial_BODIES];
    initializeCelestialBodies(solarSystem);

    printf("Welcome to the Cosmic Ballet - Simulation of the Solar System!\n");
    printf("This is a mesmerizing journey amongst celestial spheres...\n\n");

    for (int i = 0; i < NUM_CELestial_BODIES; i++) {
        displayCelestialBody(solarSystem[i]);
    }

    simulateOrbitAndRotation(solarSystem);
    
    printf("End of the celestial simulation...Until we meet again among the stars!\n");
    return 0;
}