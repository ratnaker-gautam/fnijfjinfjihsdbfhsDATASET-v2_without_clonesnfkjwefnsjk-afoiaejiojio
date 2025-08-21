//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define MAX_BODIES 10
#define GRAVITY_CONSTANT 6.67430e-11
#define TIME_STEP 0.01
#define WIDTH 80
#define HEIGHT 20

typedef struct {
    double x, y;  // Position
    double vx, vy; // Velocity
    double mass;   // Mass
} Body;

Body bodies[MAX_BODIES];
int body_count = 0;

// Function prototypes
void addBody(double x, double y, double vx, double vy, double mass);
void updatePositions();
void applyGravity();
void draw();
void clearScreen();

int main() {
    // Add initial bodies
    addBody(30, 10, 0, 0, 5.972e24); // Earth-like body
    addBody(70, 10, 0, 0, 7.348e22); // Moon-like body

    while(1) {
        clearScreen();
        applyGravity();
        updatePositions();
        draw();
        usleep(100000); // Sleep for 100ms
    }
    return 0;
}

void addBody(double x, double y, double vx, double vy, double mass) {
    if (body_count < MAX_BODIES) {
        bodies[body_count].x = x;
        bodies[body_count].y = y;
        bodies[body_count].vx = vx;
        bodies[body_count].vy = vy;
        bodies[body_count].mass = mass;
        body_count++;
    } else {
        printf("Maximum body limit reached.\n");
    }
}

void updatePositions() {
    for (int i = 0; i < body_count; i++) {
        bodies[i].x += bodies[i].vx * TIME_STEP;
        bodies[i].y += bodies[i].vy * TIME_STEP;
    }
}

void applyGravity() {
    for (int i = 0; i < body_count; i++) {
        for (int j = i + 1; j < body_count; j++) {
            double dx = bodies[j].x - bodies[i].x;
            double dy = bodies[j].y - bodies[i].y;
            double distance = sqrt(dx * dx + dy * dy);
            if (distance == 0) continue; // Avoid division by zero

            double force = (GRAVITY_CONSTANT * bodies[i].mass * bodies[j].mass) / (distance * distance);
            double ax = force * (dx / distance) / bodies[i].mass;
            double ay = force * (dy / distance) / bodies[i].mass;

            bodies[i].vx += ax * TIME_STEP;
            bodies[i].vy += ay * TIME_STEP;

            // Apply reciprocal force
            double ax2 = -force * (dx / distance) / bodies[j].mass;
            double ay2 = -force * (dy / distance) / bodies[j].mass;

            bodies[j].vx += ax2 * TIME_STEP;
            bodies[j].vy += ay2 * TIME_STEP;
        }
    }
}

void draw() {
    char field[HEIGHT][WIDTH];
    for (int i = 0; i < HEIGHT; i++)
        for (int j = 0; j < WIDTH; j++)
            field[i][j] = ' ';

    for (int i = 0; i < body_count; i++) {
        int x = (int)(bodies[i].x);
        int y = (int)(bodies[i].y);
        if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
            field[y][x] = '*'; // Draw a body as a star
        }
    }

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            putchar(field[i][j]);
        }
        putchar('\n');
    }
}

void clearScreen() {
    printf("\033[H\033[J"); // ANSI escape code to clear the screen
}