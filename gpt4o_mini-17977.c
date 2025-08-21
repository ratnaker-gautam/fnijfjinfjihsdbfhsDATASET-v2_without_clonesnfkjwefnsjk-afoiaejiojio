//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define WIDTH 50
#define HEIGHT 20
#define G 1.0 // Gravitational constant
#define TIME_STEP 0.1 // Time step for each iteration
#define NUM_BODIES 5

typedef struct {
    double x, y; // Position
    double vx, vy; // Velocity
    double mass; // Mass
} Body;

Body bodies[NUM_BODIES];

void initialize_bodies() {
    for (int i = 0; i < NUM_BODIES; i++) {
        bodies[i].x = rand() % WIDTH;
        bodies[i].y = rand() % HEIGHT;
        bodies[i].vx = (rand() % 100) / 100.0 - 0.5; // Random velocity
        bodies[i].vy = (rand() % 100) / 100.0 - 0.5; // Random velocity
        bodies[i].mass = rand() % 10 + 1; // Random mass between 1 and 10
    }
}

void update_body_position(Body *body) {
    body->x += body->vx * TIME_STEP;
    body->y += body->vy * TIME_STEP;

    // Wrap around if it goes out of bounds
    if (body->x < 0) body->x += WIDTH;
    if (body->y < 0) body->y += HEIGHT;
    if (body->x >= WIDTH) body->x -= WIDTH;
    if (body->y >= HEIGHT) body->y -= HEIGHT;
}

void print_space() {
    char space[HEIGHT][WIDTH];
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            space[i][j] = ' ';
        }
    }

    for (int i = 0; i < NUM_BODIES; i++) {
        int x = (int)(round(bodies[i].x));
        int y = (int)(round(bodies[i].y));
        if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
            space[y][x] = 'O'; // Representing body
        }
    }

    printf("\033[H\033[J"); // Clear the terminal
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            putchar(space[i][j]);
        }
        putchar('\n');
    }
}

void calculate_gravitational_forces() {
    for (int i = 0; i < NUM_BODIES; i++) {
        double fx = 0.0;
        double fy = 0.0;

        for (int j = 0; j < NUM_BODIES; j++) {
            if (i != j) {
                double dx = bodies[j].x - bodies[i].x;
                double dy = bodies[j].y - bodies[i].y;
                double distance_squared = dx * dx + dy * dy;

                if (distance_squared > 0) {
                    double distance = sqrt(distance_squared);
                    double force = (G * bodies[i].mass * bodies[j].mass) / distance_squared;
                    fx += force * (dx / distance);
                    fy += force * (dy / distance);
                }
            }
        }

        bodies[i].vx += (fx / bodies[i].mass) * TIME_STEP;
        bodies[i].vy += (fy / bodies[i].mass) * TIME_STEP;
    }
}

int main() {
    srand(time(NULL));
    initialize_bodies();

    while (1) {
        calculate_gravitational_forces();
        for (int i = 0; i < NUM_BODIES; i++) {
            update_body_position(&bodies[i]);
        }
        print_space();
        usleep(200000); // Sleep for 200 milliseconds
    }

    return 0;
}