//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: configurable
#include <stdio.h>
#include <math.h>

#define G 6.67430e-11  // Gravitational constant
#define MAX_BODIES 100 // Maximum number of celestial bodies

typedef struct {
    char name[20];
    double mass;       // Mass in kg
    double position[3]; // Position in 3D space (x, y, z)
} CelestialBody;

typedef struct {
    CelestialBody bodies[MAX_BODIES];
    int numBodies;
} Universe;

void addBody(Universe* universe, const char* name, double mass, double x, double y, double z) {
    if (universe->numBodies < MAX_BODIES) {
        snprintf(universe->bodies[universe->numBodies].name, sizeof(universe->bodies[universe->numBodies].name), "%s", name);
        universe->bodies[universe->numBodies].mass = mass;
        universe->bodies[universe->numBodies].position[0] = x;
        universe->bodies[universe->numBodies].position[1] = y;
        universe->bodies[universe->numBodies].position[2] = z;
        universe->numBodies++;
    } else {
        printf("Universe full, cannot add more bodies.\n");
    }
}

double calculateGravity(CelestialBody* a, CelestialBody* b) {
    double dx = b->position[0] - a->position[0];
    double dy = b->position[1] - a->position[1];
    double dz = b->position[2] - a->position[2];
    double distance = sqrt(dx * dx + dy * dy + dz * dz);
    
    if (distance == 0) {
        return 0; // Avoid division by zero
    }

    return (G * a->mass * b->mass) / (distance * distance);
}

void simulateGravity(Universe* universe) {
    double gravitationalForces[MAX_BODIES][3] = {0};

    for (int i = 0; i < universe->numBodies; i++) {
        for (int j = 0; j < universe->numBodies; j++) {
            if (i != j) {
                double force = calculateGravity(&universe->bodies[i], &universe->bodies[j]);
                // Calculate unit vector for direction
                double dx = universe->bodies[j].position[0] - universe->bodies[i].position[0];
                double dy = universe->bodies[j].position[1] - universe->bodies[i].position[1];
                double dz = universe->bodies[j].position[2] - universe->bodies[i].position[2];
                double distance = sqrt(dx * dx + dy * dy + dz * dz);
                
                if (distance != 0) {
                    gravitationalForces[i][0] += force * (dx / distance);
                    gravitationalForces[i][1] += force * (dy / distance);
                    gravitationalForces[i][2] += force * (dz / distance);
                }
            }
        }
    }

    // Display gravitational forces
    for (int i = 0; i < universe->numBodies; i++) {
        printf("Gravitational force on %s: F_x = %.2e, F_y = %.2e, F_z = %.2e\n", 
               universe->bodies[i].name, 
               gravitationalForces[i][0], 
               gravitationalForces[i][1], 
               gravitationalForces[i][2]);
    }
}

void printUniverse(const Universe* universe) {
    printf("Current state of the universe:\n");
    for (int i = 0; i < universe->numBodies; i++) {
        printf("Body %s: Mass = %.2e kg, Position = (%.2f, %.2f, %.2f)\n", 
               universe->bodies[i].name, 
               universe->bodies[i].mass, 
               universe->bodies[i].position[0], 
               universe->bodies[i].position[1], 
               universe->bodies[i].position[2]);
    }
}

int main() {
    Universe universe = {0};
    addBody(&universe, "Earth", 5.972e24, 0, 0, 0);
    addBody(&universe, "Moon", 7.347673e22, 384400000, 0, 0);
    addBody(&universe, "Mars", 6.4171e23, 227940000000, 0, 0);
    
    printUniverse(&universe);
    simulateGravity(&universe);

    return 0;
}