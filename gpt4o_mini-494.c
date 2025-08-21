//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: lively
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <time.h>

#define G 6.67430e-11 // Gravitational Constant
#define DT 1 // Time step in seconds
#define NUM_BODIES 5 // Number of celestial bodies 

// Structure to hold properties of a celestial body
typedef struct {
    double mass; // in kilograms
    double x, y; // Position in meters
    double vx, vy; // Velocity in meters/second
} Body;

// Function prototypes
void initialize_bodies(Body bodies[], int num_bodies);
void update_positions(Body bodies[], int num_bodies);
void display_positions(const Body bodies[], int num_bodies);
void calculate_gravitational_forces(Body bodies[], int num_bodies);

int main() {
    Body bodies[NUM_BODIES];
    srand(time(NULL)); // Seed random number generator

    // Initialize celestial bodies
    initialize_bodies(bodies, NUM_BODIES);
    
    printf("Welcome to the C Planet Gravity Simulation!\n");
    printf("---------------------------------------------\n");
    printf("Press Ctrl+C to exit the simulation.\n");

    // Run the simulation
    while (1) {
        calculate_gravitational_forces(bodies, NUM_BODIES);
        update_positions(bodies, NUM_BODIES);
        display_positions(bodies, NUM_BODIES);
        usleep(100000); // Sleep for 0.1 seconds to slow down the output
    }

    return 0;
}

// Function to initialize celestial bodies with random properties
void initialize_bodies(Body bodies[], int num_bodies) {
    for (int i = 0; i < num_bodies; i++) {
        bodies[i].mass = (rand() % 10 + 1) * 1e24; // Random mass between 1e24 and 1e25 kg
        bodies[i].x = rand() % 1000 - 500; // Random position in a range
        bodies[i].y = rand() % 1000 - 500; // Random position in a range
        bodies[i].vx = (rand() % 200 - 100) * 1e3; // Random velocity
        bodies[i].vy = (rand() % 200 - 100) * 1e3; // Random velocity

        printf("Body %d - Mass: %.2e kg, Position: (%.2f, %.2f) m, Velocity: (%.2f, %.2f) m/s\n", 
            i, bodies[i].mass, bodies[i].x, bodies[i].y, bodies[i].vx, bodies[i].vy);
    }
}

// Function to update positions of the bodies based on their velocities
void update_positions(Body bodies[], int num_bodies) {
    for (int i = 0; i < num_bodies; i++) {
        bodies[i].x += bodies[i].vx * DT;
        bodies[i].y += bodies[i].vy * DT;
    }
}

// Function to display current positions of the bodies
void display_positions(const Body bodies[], int num_bodies) {
    printf("\nCurrent Positions and Velocities:\n");
    for (int i = 0; i < num_bodies; i++) {
        printf("Body %d - Position: (%.2f, %.2f) m, Velocity: (%.2f, %.2f) m/s\n", 
            i, bodies[i].x, bodies[i].y, bodies[i].vx, bodies[i].vy);
    }
    printf("---------------------------------------------\n");
}

// Function to calculate gravitational forces between bodies and update velocities
void calculate_gravitational_forces(Body bodies[], int num_bodies) {
    double ax[num_bodies], ay[num_bodies];
    
    for (int i = 0; i < num_bodies; i++) {
        ax[i] = 0;
        ay[i] = 0;

        for (int j = 0; j < num_bodies; j++) {
            if (i != j) {
                double dx = bodies[j].x - bodies[i].x;
                double dy = bodies[j].y - bodies[i].y;
                double distance = sqrt(dx * dx + dy * dy);
                double force = (G * bodies[i].mass * bodies[j].mass) / (distance * distance);

                ax[i] += force * dx / (distance * bodies[i].mass); // Acceleration = Force / Mass
                ay[i] += force * dy / (distance * bodies[i].mass);
            }
        }
    }

    // Update velocities based on calculated accelerations
    for (int i = 0; i < num_bodies; i++) {
        bodies[i].vx += ax[i] * DT;
        bodies[i].vy += ay[i] * DT;
    }
}