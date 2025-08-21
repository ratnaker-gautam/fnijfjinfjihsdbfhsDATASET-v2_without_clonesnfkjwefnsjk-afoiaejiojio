//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <pthread.h>
#include <unistd.h>

#define NUM_CELestial_BODIES 9
#define SIMULATION_TIME 100 // in seconds
#define ZOOM_FACTOR 10

typedef struct {
    char *name;
    double distanceFromSun; // in million kilometers
    double orbitSpeed; // in km/s
    double angle; // current orbital angle
} CelestialBody;

CelestialBody solarSystem[NUM_CELestial_BODIES] = {
    { "Mercury", 57.91, 47.87, 0.0 },
    { "Venus", 108.21, 35.02, 0.0 },
    { "Earth", 149.60, 29.79, 0.0 },
    { "Mars", 227.92, 24.07, 0.0 },
    { "Jupiter", 778.57, 13.07, 0.0 },
    { "Saturn", 1433.53, 9.69, 0.0 },
    { "Uranus", 2872.46, 6.81, 0.0 },
    { "Neptune", 4495.06, 5.43, 0.0 },
    { "Pluto", 5906.38, 4.74, 0.0 }
};

pthread_mutex_t lock;

void *simulate_orbit(void *arg) {
    CelestialBody *body = (CelestialBody *)arg;
    for (int t = 0; t < SIMULATION_TIME; t++) {
        pthread_mutex_lock(&lock);
        body->angle += body->orbitSpeed / ZOOM_FACTOR; // Adjusting the speed for better visualization
        if (body->angle >= 360.0) {
            body->angle -= 360.0;
        }
        pthread_mutex_unlock(&lock);
        sleep(1); // Update every second
    }
    return NULL;
}

void print_solar_system() {
    for (int i = 0; i < NUM_CELestial_BODIES; i++) {
        pthread_mutex_lock(&lock);
        printf("%s: Distance from Sun: %.2f million km, Angle: %.2f degrees\n",
               solarSystem[i].name,
               solarSystem[i].distanceFromSun,
               solarSystem[i].angle);
        pthread_mutex_unlock(&lock);
    }
}

int main() {
    pthread_t threads[NUM_CELestial_BODIES];
    pthread_mutex_init(&lock, NULL);

    // Creating threads for each celestial body
    for (int i = 0; i < NUM_CELestial_BODIES; i++) {
        pthread_create(&threads[i], NULL, simulate_orbit, (void *)&solarSystem[i]);
    }

    for (int t = 0; t < SIMULATION_TIME; t++) {
        print_solar_system();
        sleep(1); // Print the solar system's status every second
    }

    // Join threads
    for (int i = 0; i < NUM_CELestial_BODIES; i++) {
        pthread_join(threads[i], NULL);
    }

    pthread_mutex_destroy(&lock);
    return 0;
}