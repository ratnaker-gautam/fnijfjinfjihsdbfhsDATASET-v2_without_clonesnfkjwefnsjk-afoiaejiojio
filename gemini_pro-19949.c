//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: relaxed
/* A delightful simulation of projectile motion with spin */

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265

// Gravity, the constant companion of projectiles
#define GRAVITY 9.80665

// Coefficient of restitution, the bounciness of our little ball
#define COR 0.9

// Simulation parameters, tweak them to add some pizzazz
#define INITIAL_VELOCITY 9.8
#define INITIAL_ANGLE 45
#define SPIN_RATE 100

// Our bouncy ball, a humble struct representing its state
typedef struct {
    double x, y;        // Position in the x-y plane
    double vx, vy;     // Velocity components
    double spin;        // Spin rate, because it looks cool
    double radius;      // Size does matter, for collisions
} Ball;

// Initialize our ball with some initial conditions
void init_ball(Ball *ball) {
    ball->x = 0;
    ball->y = 0;
    ball->vx = INITIAL_VELOCITY * cos(INITIAL_ANGLE * PI / 180);
    ball->vy = INITIAL_VELOCITY * sin(INITIAL_ANGLE * PI / 180);
    ball->spin = SPIN_RATE;
    ball->radius = 0.1;
}

// Update the ball's position and velocity based on gravity and spin
void update_ball(Ball *ball, double dt) {
    // Gravity's pull, relentlessly dragging our ball down
    ball->vy -= GRAVITY * dt;

    // Spin, the silent force that makes it twirl
    ball->spin -= 0.1 * dt;
    ball->vx += (ball->spin * ball->vy) * dt;

    // Update the ball's position based on its velocity
    ball->x += ball->vx * dt;
    ball->y += ball->vy * dt;
}

// Handle the collision with the ground, ensuring a realistic bounce
void handle_ground_collision(Ball *ball) {
    if (ball->y < ball->radius) {
        ball->y = ball->radius;
        ball->vy *= -COR;
    }
}

// Check if the ball has gone out of bounds, wrapping it around if necessary
void handle_bounds(Ball *ball) {
    if (ball->x < 0 || ball->x > 10) {
        ball->x = fmod(ball->x, 10);
    }
    if (ball->y < 0 || ball->y > 10) {
        ball->y = fmod(ball->y, 10);
    }
}

// Draw the ball using ASCII art, a masterpiece of simplicity
void draw_ball(Ball *ball) {
    printf("Ball: x=%f, y=%f, vx=%f, vy=%f, spin=%f\n", ball->x, ball->y, ball->vx, ball->vy, ball->spin);
}

int main(void) {
    // Create our ball and initialize it
    Ball ball;
    init_ball(&ball);

    // Time step, the smaller the better (but don't overdo it)
    double dt = 0.01;

    // The main simulation loop, where the magic happens
    for (int i = 0; i < 1000; i++) {
        // Update the ball's state for a single time step
        update_ball(&ball, dt);

        // Handle collisions with the ground
        handle_ground_collision(&ball);

        // Wrap the ball around if it goes out of bounds
        handle_bounds(&ball);

        // Draw the ball's current state to the console
        draw_ball(&ball);
    }

    return 0;
}