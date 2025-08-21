//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: romantic
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <unistd.h>

#define G 6.67430e-11 // Gravitational constant
#define TIME_STEP 0.01 // Time step for simulation
#define TOTAL_TIME 10.0 // Total simulation time
#define MAX_POS 50.0 // Maximum position value for visualization
#define MIN_POS -50.0 // Minimum position value for visualization

typedef struct {
    double x;
    double y;
    double mass;
    double vx;
    double vy;
} Body;

void initializeBodies(Body *body1, Body *body2) {
    body1->x = -20.0;
    body1->y = 0.0;
    body1->mass = 5.0e24; // Mass of the body (in kg)
    body1->vx = 0.0;
    body1->vy = 2.0;

    body2->x = 20.0;
    body2->y = 0.0;
    body2->mass = 5.0e24; // Mass of the body (in kg)
    body2->vx = 0.0;
    body2->vy = -2.0;
}

void updatePosition(Body *body, double dt) {
    body->x += body->vx * dt;
    body->y += body->vy * dt;
}

void updateVelocity(Body *body1, Body *body2, double dt) {
    double dx = body2->x - body1->x;
    double dy = body2->y - body1->y;
    double distance = sqrt(dx * dx + dy * dy);
    double force = (G * body1->mass * body2->mass) / (distance * distance);

    double fx = force * (dx / distance);
    double fy = force * (dy / distance);

    body1->vx += (fx / body1->mass) * dt;
    body1->vy += (fy / body1->mass) * dt;

    body2->vx -= (fx / body2->mass) * dt;
    body2->vy -= (fy / body2->mass) * dt;
}

void render(Body *body1, Body *body2, double time) {
    system("clear"); // Clear the console before rendering
    printf("Time: %.2f seconds\n", time);
    
    for (double y = MAX_POS; y >= MIN_POS; y--) {
        for (double x = MIN_POS; x <= MAX_POS; x++) {
            if (fabs(x - body1->x) < 1.0 && fabs(y - body1->y) < 1.0) {
                printf("A"); // Body 1 represents "A" for Affection
            } else if (fabs(x - body2->x) < 1.0 && fabs(y - body2->y) < 1.0) {
                printf("B"); // Body 2 represents "B" for Beloved
            } else {
                printf(" "); // Empty space
            }
            printf(" ");
        }
        printf("\n");
    }
    printf("\n");
}

int main() {
    Body body1, body2;
    initializeBodies(&body1, &body2);
    
    for (double time = 0.0; time < TOTAL_TIME; time += TIME_STEP) {
        updateVelocity(&body1, &body2, TIME_STEP);
        updatePosition(&body1, TIME_STEP);
        updatePosition(&body2, TIME_STEP);
        render(&body1, &body2, time);
        usleep(100000); // Sleep for a while to create an animation effect
    }

    return 0;
}