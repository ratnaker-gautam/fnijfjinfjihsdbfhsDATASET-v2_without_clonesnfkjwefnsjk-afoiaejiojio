//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h> // For sleep()
#include <time.h>

#define G 6.67430e-11 // Gravitational constant
#define WIDTH 80
#define HEIGHT 20

typedef struct {
    double mass;
    double posX;
    double posY;
    double velX;
    double velY;
} Planet;

void calculate_gravity(Planet *p1, Planet *p2) {
    double deltaX = p2->posX - p1->posX;
    double deltaY = p2->posY - p1->posY;
    double distance = sqrt(deltaX * deltaX + deltaY * deltaY);
    if (distance == 0) return; // Prevent division by zero
    double force = (G * p1->mass * p2->mass) / (distance * distance);
    double forceX = force * (deltaX / distance);
    double forceY = force * (deltaY / distance);
    p1->velX += forceX / p1->mass;
    p1->velY += forceY / p1->mass;
    p2->velX -= forceX / p2->mass;
    p2->velY -= forceY / p2->mass;
}

void update_position(Planet *planet, double dt) {
    planet->posX += planet->velX * dt;
    planet->posY += planet->velY * dt;
}

void draw_planets(Planet *planets, int num_planets) {
    char space[HEIGHT][WIDTH];
    for (int y = 0; y < HEIGHT; y++)
        for (int x = 0; x < WIDTH; x++)
            space[y][x] = ' ';

    for (int i = 0; i < num_planets; i++) {
        int px = (int)(planets[i].posX * WIDTH / 100) % WIDTH;
        int py = (int)(planets[i].posY * HEIGHT / 100) % HEIGHT;

        if (px >= 0 && px < WIDTH && py >= 0 && py < HEIGHT) {
            space[py][px] = 'O';
        }
    }

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf("%c", space[y][x]);
        }
        printf("\n");
    }
}

int main() {
    int num_planets = 5;
    Planet planets[5] = {
        {5.972e24, 50, 50, 0, 0},       // Earth
        {7.348e22, 60, 50, 0, 0},       // Moon
        {1.989e30, 30, 30, 0, 0},       // Sun
        {6.42e23, 70, 50, 0, 0.01},     // Mars
        {1.898e27, 90, 70, 0, -0.01}     // Jupiter
    };

    double dt = 0.1; // Time step for simulation
    int steps = 100; // Total simulation steps

    for (int step = 0; step < steps; step++) {
        for (int i = 0; i < num_planets; i++) {
            for (int j = i + 1; j < num_planets; j++) {
                calculate_gravity(&planets[i], &planets[j]);
            }
        }

        for (int i = 0; i < num_planets; i++) {
            update_position(&planets[i], dt);
        }

        // Clear the console
        printf("\033[H\033[J");
        
        draw_planets(planets, num_planets);
        printf("\nStep: %d\n", step + 1);
        usleep(500000); // Sleep for 500 milliseconds
    }

    return 0;
}