//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define G (6.67430e-11)   // Gravitational constant
#define TIME_STEP (1.0)   // time step in seconds
#define MAX_BODIES (10)    // Max number of celestial bodies

typedef struct {
    char name[20];
    double mass;          // Mass of the body in kg
    double x, y;         // Position of the body
    double vx, vy;       // Velocity of the body
} Body;

void print_state(Body bodies[], int num_bodies) {
    printf("\nCurrent State of Bodies:\n");
    for(int i = 0; i < num_bodies; i++) {
        printf("Body: %s | Mass: %.2e kg | Position: (%.2f, %.2f) | Velocity: (%.2f, %.2f)\n",
               bodies[i].name, bodies[i].mass, bodies[i].x, bodies[i].y, bodies[i].vx, bodies[i].vy);
    }
    printf("\n");
}

void update_velocities(Body bodies[], int num_bodies) {
    double ax[MAX_BODIES] = {0.0};
    double ay[MAX_BODIES] = {0.0};

    for(int i = 0; i < num_bodies; i++) {
        for(int j = 0; j < num_bodies; j++) {
            if (i != j) {
                double dx = bodies[j].x - bodies[i].x;
                double dy = bodies[j].y - bodies[i].y;
                double distance = sqrt(dx * dx + dy * dy);
                double force = (G * bodies[i].mass * bodies[j].mass) / (distance * distance);
                
                ax[i] += (force / bodies[i].mass) * (dx / distance);
                ay[i] += (force / bodies[i].mass) * (dy / distance);
            }
        }
    }

    for(int i = 0; i < num_bodies; i++) {
        bodies[i].vx += ax[i] * TIME_STEP;
        bodies[i].vy += ay[i] * TIME_STEP;
    }
}

void update_positions(Body bodies[], int num_bodies) {
    for(int i = 0; i < num_bodies; i++) {
        bodies[i].x += bodies[i].vx * TIME_STEP;
        bodies[i].y += bodies[i].vy * TIME_STEP;
    }
}

int main() {
    Body bodies[MAX_BODIES] = {
        {"Earth", 5.972e24, 0, 0, 0, 0},
        {"Moon", 7.348e22, 384400000, 0, 0, 1022},
        {"Mars", 6.4171e23, 227940000000, 0, 0, 24100}
        // Add more bodies if needed
    };
    
    int num_bodies = 3;
    
    printf("Welcome to the Planet Gravity Simulation!\n");
    printf("We have %d celestial bodies in our system!\n", num_bodies);
    print_state(bodies, num_bodies);
    
    for(int step = 0; step < 10; step++) {  // Simulate for 10 steps
        printf("Step %d:\n", step + 1);
        update_velocities(bodies, num_bodies);
        update_positions(bodies, num_bodies);
        print_state(bodies, num_bodies);
        
        // Use sleep to slow down the output for better observation
        usleep(1000000); // Sleep for 1 second
    }

    printf("Simulation ended! Explore the universe beyond!\n");
    return 0;
}