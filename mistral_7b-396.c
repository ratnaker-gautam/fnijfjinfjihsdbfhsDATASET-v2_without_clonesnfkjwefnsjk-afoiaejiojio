//MISTRAL-7B DATASET v1.0 Category: Physics simulation ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_BALLS 100

typedef struct Ball {
    double x, y, vx, vy, radius;
} Ball;

void update_position(Ball *ball, double dt) {
    ball->x += ball->vx * dt;
    ball->y += ball->vy * dt;

    if (ball->y < ball->radius) {
        ball->y = ball->radius;
        ball->vy = -fabs(ball->vy) * 0.8;
    }
}

void update_velocities(Ball *balls, int num_balls, double dt) {
    for (int i = 0; i < num_balls; i++) {
        Ball *ball = &balls[i];

        // Calculate new velocities based on position and collision detection
        double ax = 0, ay = 0;

        for (int j = 0; j < num_balls; j++) {
            if (i != j) {
                Ball *other = &balls[j];

                double dx = ball->x - other->x;
                double dy = ball->y - other->y;
                double distance = sqrt(dx * dx + dy * dy);

                if (distance < ball->radius + other->radius) {
                    // Elastic collision
                    double coefficient = 0.9;

                    ax += (other->x - ball->x) / distance * (other->vx - ball->vx) * coefficient;
                    ay += (other->y - ball->y) / distance * (other->vy - ball->vy) * coefficient;
                }
            }
        }

        ball->vx += ax * dt;
        ball->vy += ay * dt;
    }
}

int main() {
    srand(time(NULL));

    Ball balls[MAX_BALLS];

    for (int i = 0; i < MAX_BALLS; i++) {
        balls[i].x = rand() % 100;
        balls[i].y = rand() % 100;
        balls[i].vx = rand() % 10 - 5;
        balls[i].vy = rand() % 10 - 5;
        balls[i].radius = 5;
    }

    double dt = 0.01;

    while (1) {
        for (int i = 0; i < MAX_BALLS; i++) {
            update_position(&balls[i], dt);
        }

        update_velocities(balls, MAX_BALLS, dt);
    }

    return 0;
}