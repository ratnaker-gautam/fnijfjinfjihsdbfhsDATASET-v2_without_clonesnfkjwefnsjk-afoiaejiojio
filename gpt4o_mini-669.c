//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: random
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <time.h>

#define G 6.67430e-11 // Gravitational constant
#define TIMESTEP 1    // Time step in seconds
#define NUM_OBJECTS 5 // Number of celestial objects

typedef struct {
    char name[30];
    double mass;   // Mass in kg
    double position[3]; // Position in meters (x, y, z)
    double velocity[3]; // Velocity in m/s (vx, vy, vz)
} CelestialObject;

void initialize_objects(CelestialObject objects[]) {
    srand(time(NULL));

    // Initializing celestial objects with random properties
    for (int i = 0; i < NUM_OBJECTS; i++) {
        sprintf(objects[i].name, "Object_%d", i + 1);
        objects[i].mass = (rand() % 100 + 1) * 1e24; // Mass between 1e24 kg and 1e26 kg
        for (int j = 0; j < 3; j++) {
            objects[i].position[j] = (rand() % 2000 - 1000) * 1e9; // Position between -1e12 and 1e12 meters
            objects[i].velocity[j] = (rand() % 50 - 25); // Velocity between -25 and 25 m/s
        }
    }
}

void update_velocities(CelestialObject objects[], double delta_t) {
    double force[3], distance, unit_vector[3], acceleration[3];
    
    for (int i = 0; i < NUM_OBJECTS; i++) {
        for (int j = 0; j < NUM_OBJECTS; j++) {
            if (i != j) {
                // Reset forces for each object
                for (int k = 0; k < 3; k++) {
                    force[k] = 0;
                }
                
                // Calculate distance between objects
                distance = sqrt(pow(objects[j].position[0] - objects[i].position[0], 2) +
                                pow(objects[j].position[1] - objects[i].position[1], 2) + 
                                pow(objects[j].position[2] - objects[i].position[2], 2));
                
                // Calculate gravitational force
                if (distance > 0) {
                    double magnitude = G * objects[i].mass * objects[j].mass / (distance * distance);
                    for (int k = 0; k < 3; k++) {
                        unit_vector[k] = (objects[j].position[k] - objects[i].position[k]) / distance;
                        force[k] += magnitude * unit_vector[k];
                    }
                }

                // Update acceleration based on force
                for (int k = 0; k < 3; k++) {
                    acceleration[k] = force[k] / objects[i].mass;
                    objects[i].velocity[k] += acceleration[k] * delta_t;
                }
            }
        }
    }
}

void update_positions(CelestialObject objects[], double delta_t) {
    for (int i = 0; i < NUM_OBJECTS; i++) {
        for (int j = 0; j < 3; j++) {
            objects[i].position[j] += objects[i].velocity[j] * delta_t;
        }
    }
}

void print_objects(CelestialObject objects[]) {
    for (int i = 0; i < NUM_OBJECTS; i++) {
        printf("%s -> Mass: %.2e kg, Position: (%.2e, %.2e, %.2e), Velocity: (%.2f, %.2f, %.2f)\n",
               objects[i].name, objects[i].mass, 
               objects[i].position[0], objects[i].position[1], objects[i].position[2],
               objects[i].velocity[0], objects[i].velocity[1], objects[i].velocity[2]);
    }
    printf("\n");
}

int main() {
    CelestialObject objects[NUM_OBJECTS];
    
    // Initialize the celestial objects
    initialize_objects(objects);
    
    printf("Initial State of Celestial Objects:\n");
    print_objects(objects);
    
    // Simulate movement over a period of time
    for (int t = 0; t < 60; t++) { // Simulate for 60 seconds
        update_velocities(objects, TIMESTEP);
        update_positions(objects, TIMESTEP);
        
        printf("State at t = %d seconds:\n", t + 1);
        print_objects(objects);
    }
    
    return 0;
}