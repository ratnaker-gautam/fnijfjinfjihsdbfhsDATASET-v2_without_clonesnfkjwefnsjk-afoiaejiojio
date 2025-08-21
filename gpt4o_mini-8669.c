//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <pthread.h>

#define G 6.67430e-11 // Gravitational constant
#define TIME_STEP 1   // Time step in seconds
#define NUM_PLANETS 5 // Number of planets
#define WIDTH 1000    // Width of the simulation space
#define HEIGHT 1000   // Height of the simulation space

typedef struct {
    double mass;   // mass of the planet
    double posX;   // x position
    double posY;   // y position
    double velX;   // x velocity
    double velY;   // y velocity
} Planet;

Planet planets[NUM_PLANETS];

void initialize_planets() {
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].mass = (rand() % 100 + 1) * 1e24; // mass between 1e24 kg and 1e26 kg
        planets[i].posX = rand() % WIDTH; // random x position
        planets[i].posY = rand() % HEIGHT; // random y position
        planets[i].velX = ((double) rand() / RAND_MAX) * 100.0 - 50.0; // random x velocity
        planets[i].velY = ((double) rand() / RAND_MAX) * 100.0 - 50.0; // random y velocity
    }
}

double calculate_gravitational_force(Planet *p1, Planet *p2) {
    double dx = p2->posX - p1->posX;
    double dy = p2->posY - p1->posY;
    double distance = sqrt(dx * dx + dy * dy);

    if (distance == 0) return 0; // Avoid division by zero

    return G * p1->mass * p2->mass / (distance * distance);
}

void update_planets() {
    for (int i = 0; i < NUM_PLANETS; i++) {
        double totalForceX = 0, totalForceY = 0;

        for (int j = 0; j < NUM_PLANETS; j++) {
            if (i != j) {
                double force = calculate_gravitational_force(&planets[i], &planets[j]);
                double angle = atan2(planets[j].posY - planets[i].posY, planets[j].posX - planets[i].posX);
                totalForceX += force * cos(angle);
                totalForceY += force * sin(angle);
            }
        }

        // Update velocities based on total forces (F = m*a -> a = F/m)
        planets[i].velX += (totalForceX / planets[i].mass) * TIME_STEP;
        planets[i].velY += (totalForceY / planets[i].mass) * TIME_STEP;

        // Update positions based on new velocities
        planets[i].posX += planets[i].velX * TIME_STEP;
        planets[i].posY += planets[i].velY * TIME_STEP;

        // Keep planets within bounds
        if (planets[i].posX < 0) planets[i].posX = 0;
        if (planets[i].posX >= WIDTH) planets[i].posX = WIDTH - 1;
        if (planets[i].posY < 0) planets[i].posY = 0;
        if (planets[i].posY >= HEIGHT) planets[i].posY = HEIGHT - 1;
    }
}

void print_planets() {
    printf("Planet States:\n");
    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("Planet %d: Mass = %.2e kg, Position = (%.2f, %.2f), Velocity = (%.2f, %.2f)\n",
               i, planets[i].mass, planets[i].posX, planets[i].posY, planets[i].velX, planets[i].velY);
    }
}

int main() {
    srand(time(NULL)); // Seed for random number generation
    initialize_planets();

    for (int t = 0; t < 100; t++) { // Run the simulation for 100 time steps
        update_planets();
        print_planets();
        printf("\n"); // Print a new line for readability
    }

    return 0;
}