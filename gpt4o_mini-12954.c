//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h> // For sleep function

#define NUM_CELESTIAL_BODIES 8
#define PI 3.14159265

typedef struct {
    char name[20];
    double distance_from_sun; // in kilometers
    double orbital_speed; // in kilometers per hour
    double angle; // current angle in degrees
} CelestialBody;

void initialize_solar_system(CelestialBody solar_system[]) {
    // Initialize the solar system with the planets
    strcpy(solar_system[0].name, "Mercury");
    solar_system[0].distance_from_sun = 57909176; // km
    solar_system[0].orbital_speed = 47.87; // km/h
    solar_system[0].angle = 0.0;

    strcpy(solar_system[1].name, "Venus");
    solar_system[1].distance_from_sun = 108208000; // km
    solar_system[1].orbital_speed = 35.02; // km/h
    solar_system[1].angle = 0.0;

    strcpy(solar_system[2].name, "Earth");
    solar_system[2].distance_from_sun = 149597870; // km
    solar_system[2].orbital_speed = 29.78; // km/h
    solar_system[2].angle = 0.0;

    strcpy(solar_system[3].name, "Mars");
    solar_system[3].distance_from_sun = 227943824; // km
    solar_system[3].orbital_speed = 24.07; // km/h
    solar_system[3].angle = 0.0;
    
    strcpy(solar_system[4].name, "Jupiter");
    solar_system[4].distance_from_sun = 778340821; // km
    solar_system[4].orbital_speed = 13.07; // km/h
    solar_system[4].angle = 0.0;

    strcpy(solar_system[5].name, "Saturn");
    solar_system[5].distance_from_sun = 1426666422; // km
    solar_system[5].orbital_speed = 9.68; // km/h
    solar_system[5].angle = 0.0;

    strcpy(solar_system[6].name, "Uranus");
    solar_system[6].distance_from_sun = 2870658186; // km
    solar_system[6].orbital_speed = 6.81; // km/h
    solar_system[6].angle = 0.0;

    strcpy(solar_system[7].name, "Neptune");
    solar_system[7].distance_from_sun = 4498396441; // km
    solar_system[7].orbital_speed = 5.43; // km/h
    solar_system[7].angle = 0.0;    
}

void update_orbit(CelestialBody *body, double time_hours) {
    // Update the angle of the celestial body based on its orbital speed
    double distance_covered = body->orbital_speed * time_hours;
    double angle_moved = (distance_covered / (2 * PI * body->distance_from_sun)) * 360.0; // Convert distance to angle
    body->angle += angle_moved;
    if (body->angle >= 360.0) {
        body->angle -= 360.0; // Keep the angle within 0-360 degrees
    }
}

void display_solar_system(CelestialBody solar_system[]) {
    printf("\nCurrent positions of the celestial bodies:\n");
    for (int i = 0; i < NUM_CELESTIAL_BODIES; i++) {
        printf("%s is at an angle of %.2f degrees, Distance from Sun: %.2f km\n", 
               solar_system[i].name,
               solar_system[i].angle,
               solar_system[i].distance_from_sun);
    }
}

int main() {
    CelestialBody solar_system[NUM_CELESTIAL_BODIES];
    initialize_solar_system(solar_system);

    int elapsed_time_hours = 0;

    // Simulate for a specific number of hours
    for (elapsed_time_hours = 0; elapsed_time_hours < 24; elapsed_time_hours++) {
        // Update each celestial body's position
        for (int i = 0; i < NUM_CELESTIAL_BODIES; i++) {
            update_orbit(&solar_system[i], 1.0); // Update for 1 hour
        }

        // Display current positions of the celestial bodies
        display_solar_system(solar_system);
        
        printf("\n--- Hour %d ---\n", elapsed_time_hours + 1);
        sleep(1); // Sleep for a second to simulate time passing
    }

    return 0;
}