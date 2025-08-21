//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define WIDTH 80
#define HEIGHT 20
#define MAX_BODIES 5
#define GRAVITY_CONSTANT 6.67430e-11

typedef struct {
    double mass;
    double x;
    double y;
    double vx;
    double vy;
} Body;

Body bodies[MAX_BODIES];
int body_count = 0;

void initialize_bodies() {
    bodies[0] = (Body){5.972e24, 40, 10, 0, 0}; // Earth-like body
    bodies[1] = (Body){7.348e22, 40 + 10, 10, 0, 0}; // Moon like body
    bodies[2] = (Body){1.989e30, 40, 5, 0, 0}; // Sun-like body
    body_count = 3;
}

void update_positions(double time_step) {
    for (int i = 0; i < body_count; i++) {
        for (int j = 0; j < body_count; j++) {
            if (i != j) {
                double dx = bodies[j].x - bodies[i].x;
                double dy = bodies[j].y - bodies[i].y;
                double distance = sqrt(dx * dx + dy * dy);
                if (distance > 0) {
                    double force = (GRAVITY_CONSTANT * bodies[i].mass * bodies[j].mass) / (distance * distance);
                    double ax = force / bodies[i].mass * (dx / distance);
                    double ay = force / bodies[i].mass * (dy / distance);
                    bodies[i].vx += ax * time_step;
                    bodies[i].vy += ay * time_step;
                }
            }
        }
    }
    
    for (int i = 0; i < body_count; i++) {
        bodies[i].x += bodies[i].vx * time_step;
        bodies[i].y += bodies[i].vy * time_step;
    }
}

void draw_space() {
    char space[HEIGHT][WIDTH];

    // Clear the space
    for (int y = 0; y < HEIGHT; y++)
        for (int x = 0; x < WIDTH; x++)
            space[y][x] = ' ';

    // Draw bodies
    for (int i = 0; i < body_count; i++) {
        int x = (int)bodies[i].x;
        int y = HEIGHT - (int)bodies[i].y - 1; // Invert Y for display
        if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
            space[y][x] = 'o'; // Represent body with 'o'
        }
    }

    // Print space
    for (int y = HEIGHT - 1; y >= 0; y--) {
        for (int x = 0; x < WIDTH; x++) {
            printf("%c", space[y][x]);
        }
        printf("\n");
    }

    // Print some info
    printf("Gravitational Bodies Simulation\n");
    printf("------------------------------------------------\n");
    for (int i = 0; i < body_count; i++) {
        printf("Body %d: Mass: %e kg, Position: (%.2f, %.2f), Velocity: (%.2f, %.2f)\n",
               i, bodies[i].mass, bodies[i].x, bodies[i].y, bodies[i].vx, bodies[i].vy);
    }
}

int main() {
    double time_step = 0.1; // seconds
    initialize_bodies();

    while (1) {
        system("clear"); // Clear the console (Linux)
        draw_space();
        update_positions(time_step);
        usleep(100000); // Sleep for a while to slow down the simulation
    }
    
    return 0;
}