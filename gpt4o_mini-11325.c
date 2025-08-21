//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <math.h>

#define NUM_PLANETS 8
#define SIMULATION_TIME 100  // seconds
#define ORBITAL_STEP 0.1     // radians
#define DEFAULT_ORBITAL_SPEED 1 // radians per second

typedef struct {
    char name[20];
    double distance_from_sun; // in million km
    double angle;             // current angle in orbit
    double orbital_speed;     // speed in radians/second
} Planet;

Planet solar_system[NUM_PLANETS];

pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

void* orbit_planet(void* arg) {
    Planet* planet = (Planet*) arg;
    double radians;

    for (double t = 0; t < SIMULATION_TIME; t += ORBITAL_STEP) {
        pthread_mutex_lock(&mutex);

        planet->angle += planet->orbital_speed * ORBITAL_STEP;
        if (planet->angle >= 2 * M_PI) {
            planet->angle -= 2 * M_PI; // reset angle after full orbit
        }

        // calculate x, y position (assuming circular orbit)
        double x = planet->distance_from_sun * cos(planet->angle);
        double y = planet->distance_from_sun * sin(planet->angle);
        
        printf("%s is at position (%.2f, %.2f) at time %.2fs\n", planet->name, x, y, t);
        
        pthread_mutex_unlock(&mutex);

        // sleep to simulate real time passage
        usleep(100000);  // 0.1 seconds
    }
    return NULL;
}

void initialize_solar_system() {
    strcpy(solar_system[0].name, "Mercury");
    solar_system[0].distance_from_sun = 57.91; // million km
    solar_system[0].orbital_speed = 4.74;

    strcpy(solar_system[1].name, "Venus");
    solar_system[1].distance_from_sun = 108.2; // million km
    solar_system[1].orbital_speed = 3.50;

    strcpy(solar_system[2].name, "Earth");
    solar_system[2].distance_from_sun = 149.6; // million km
    solar_system[2].orbital_speed = 2.98;

    strcpy(solar_system[3].name, "Mars");
    solar_system[3].distance_from_sun = 227.9; // million km
    solar_system[3].orbital_speed = 2.41;

    strcpy(solar_system[4].name, "Jupiter");
    solar_system[4].distance_from_sun = 778.5; // million km
    solar_system[4].orbital_speed = 1.31;

    strcpy(solar_system[5].name, "Saturn");
    solar_system[5].distance_from_sun = 1427;  // million km
    solar_system[5].orbital_speed = 0.97;

    strcpy(solar_system[6].name, "Uranus");
    solar_system[6].distance_from_sun = 2871;  // million km
    solar_system[6].orbital_speed = 0.68;

    strcpy(solar_system[7].name, "Neptune");
    solar_system[7].distance_from_sun = 4497;  // million km
    solar_system[7].orbital_speed = 0.54;
}

int main() {
    pthread_t threads[NUM_PLANETS];

    initialize_solar_system();

    for (int i = 0; i < NUM_PLANETS; i++) {
        pthread_create(&threads[i], NULL, orbit_planet, (void*)&solar_system[i]);
    }

    for (int i = 0; i < NUM_PLANETS; i++) {
        pthread_join(threads[i], NULL);
    }

    pthread_mutex_destroy(&mutex);
    return 0;
}