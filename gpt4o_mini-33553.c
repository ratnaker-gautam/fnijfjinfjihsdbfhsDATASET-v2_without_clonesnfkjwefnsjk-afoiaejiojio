//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define GRAVITY 9.81
#define TIME_STEP 0.1
#define COLLISION_EFFICIENCY 0.8

typedef struct {
    double x, y;       // Position
    double vx, vy;     // Velocity
    double radius;     // Radius
} Sphere;

// Function to update the position of each sphere
void updatePosition(Sphere *sphere) {
    sphere->vy -= GRAVITY * TIME_STEP; // Apply gravity
    sphere->x += sphere->vx * TIME_STEP; // Update x position
    sphere->y += sphere->vy * TIME_STEP; // Update y position

    // Check for ground collision
    if (sphere->y - sphere->radius < 0) {
        sphere->y = sphere->radius; // Reset position to ground level
        sphere->vy = -sphere->vy * COLLISION_EFFICIENCY; // Reflect the velocity
    }
}

// Function to check for collision between two spheres
int checkCollision(Sphere *a, Sphere *b) {
    double distance = sqrt(pow(a->x - b->x, 2) + pow(a->y - b->y, 2));
    return (distance < (a->radius + b->radius));
}

// Function to handle collision response
void handleCollision(Sphere *a, Sphere *b) {
    double tempVx = a->vx;
    double tempVy = a->vy;

    // Swap velocities with a little reduction in speed
    a->vx = b->vx * COLLISION_EFFICIENCY;
    a->vy = b->vy * COLLISION_EFFICIENCY;
    b->vx = tempVx * COLLISION_EFFICIENCY;
    b->vy = tempVy * COLLISION_EFFICIENCY;
}

// Function to display the current state of the simulation
void displaySpaces(Sphere *spheres, int count) {
    printf("\033[H\033[J"); // Clear terminal (ANSI escape codes)

    for (int i = 0; i < count; i++) {
        for (int j = 0; j < 80; j++) {
            for (int k = 0; k < 24; k++) {
                if ((int)(spheres[i].x) == j && (int)(spheres[i].y) == k) {
                    printf("O");
                } else if ((k == 23) && (j < 80)) {
                    printf("-");
                } else {
                    printf(" ");
                }
            }
            printf("\n");
        }
    }
}

int main() {
    int n;
    printf("Enter the number of spheres: ");
    scanf("%d", &n);
    
    Sphere *spheres = (Sphere *)malloc(n * sizeof(Sphere));

    // Initialize spheres with random positions and velocities
    for (int i = 0; i < n; i++) {
        spheres[i].x = rand() % 80;          // Random x position
        spheres[i].y = rand() % 20 + 10;     // Random y position (above the ground)
        spheres[i].vx = (rand() % 20 - 10) / 10.0; // Random horizontal velocity
        spheres[i].vy = (rand() % 20) / 10.0; // Random vertical velocity
        spheres[i].radius = 1.0;              // Set constant radius
    }

    while (1) {
        displaySpaces(spheres, n);

        for (int i = 0; i < n; i++) {
            updatePosition(&spheres[i]);
        }

        // Handle collisions
        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                if (checkCollision(&spheres[i], &spheres[j])) {
                    handleCollision(&spheres[i], &spheres[j]);
                }
            }
        }

        usleep(100000); // Sleep for 100ms
    }
    
    free(spheres);
    return 0;
}