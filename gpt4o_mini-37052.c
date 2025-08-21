//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define NUM_PLANETS 8

typedef struct {
    char* name;
    double distance_from_sun; // in million km
    double size; // in km
    double orbital_speed; // in km/s
    double angle; // Current angle in orbit (degrees)
} Planet;

void initialize_planets(Planet planets[]) {
    planets[0] = (Planet){"Mercury", 57.91, 4.88, 47.87, 0.0};
    planets[1] = (Planet){"Venus", 108.2, 12.104, 35.02, 0.0};
    planets[2] = (Planet){"Earth", 149.6, 12.742, 29.78, 0.0};
    planets[3] = (Planet){"Mars", 227.9, 6.779, 24.07, 0.0};
    planets[4] = (Planet){"Jupiter", 778.6, 139.82, 13.07, 0.0};
    planets[5] = (Planet){"Saturn", 1439, 116.46, 9.69, 0.0};
    planets[6] = (Planet){"Uranus", 2871, 50.724, 6.81, 0.0};
    planets[7] = (Planet){"Neptune", 4497.1, 49.244, 5.43, 0.0};
}

void update_orbits(Planet planets[], double delta_time) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].angle += (planets[i].orbital_speed * delta_time) / (planets[i].distance_from_sun * M_PI * 2 / 360);
        if (planets[i].angle >= 360.0) {
            planets[i].angle -= 360.0;
        }
    }
}

void display_solar_system(const Planet planets[]) {
    printf("\n------------------ Solar System Simulation ------------------\n");
    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("Planet: %s | Distance from Sun: %.2f million km | Size: %.2f km | Orbital Speed: %.2f km/s | Current Angle: %.2f degrees\n",
               planets[i].name,
               planets[i].distance_from_sun,
               planets[i].size,
               planets[i].orbital_speed,
               planets[i].angle);
    }
    printf("-------------------------------------------------------------\n\n");
}

void simulate_solar_system(int seconds) {
    Planet planets[NUM_PLANETS];
    initialize_planets(planets);

    for (int t = 0; t < seconds; t++) {
        update_orbits(planets, 1.0); // update for each second
        display_solar_system(planets);
        sleep(1); // sleep for 1 second
    }
}

int main() {
    int simulation_time = 10; // Seconds
    printf("Welcome to the Solar System Simulation!\n");
    printf("Simulation will run for %d seconds...\n", simulation_time);
    simulate_solar_system(simulation_time);
    printf("Simulation completed! Thank you for exploring the Solar System.\n");
    return 0;
}