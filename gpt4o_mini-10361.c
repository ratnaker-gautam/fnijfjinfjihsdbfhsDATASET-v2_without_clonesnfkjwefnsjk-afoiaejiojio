//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <math.h>

#define WIDTH 40
#define HEIGHT 20
#define GRAVITY 0.1
#define BOUNCE_DECREMENT 0.7
#define INITIAL_VELOCITY 1.0

typedef struct {
    float x, y;       // Position of the ball
    float vx, vy;     // Velocity of the ball
    int running;      // Flag to control the simulation loop
} Ball;

Ball ball;

void *update_ball(void *arg) {
    while (ball.running) {
        // Apply gravity
        ball.vy += GRAVITY;

        // Update position
        ball.x += ball.vx;
        ball.y += ball.vy;

        // Check for collision with the walls
        if (ball.x < 0 || ball.x >= WIDTH) {
            ball.vx = -ball.vx * BOUNCE_DECREMENT; // Bounce off vertical walls
            ball.x = (ball.x < 0) ? 0 : WIDTH - 1;
        }

        if (ball.y < 0 || ball.y >= HEIGHT) {
            ball.vy = -ball.vy * BOUNCE_DECREMENT; // Bounce off horizontal walls
            ball.y = (ball.y < 0) ? 0 : HEIGHT - 1;
        }

        usleep(50000); // Sleep for 50 milliseconds
    }
    return NULL;
}

void *render(void *arg) {
    while (ball.running) {
        // Clear console
        printf("\033[H\033[J");

        // Render the ball's position
        for (int i = 0; i < HEIGHT; i++) {
            for (int j = 0; j < WIDTH; j++) {
                if ((int)ball.x == j && (int)ball.y == i) {
                    putchar('O'); // Render ball
                } else {
                    putchar(' ');
                }
            }
            putchar('\n');
        }

        usleep(100000); // Refresh rate (render every 100 milliseconds)
    }
    return NULL;
}

int main() {
    ball.x = WIDTH / 2; // Start in the middle
    ball.y = HEIGHT / 2; // Start in the middle
    ball.vx = INITIAL_VELOCITY * (rand() % 2 == 0 ? 1 : -1); // Random initial horizontal velocity
    ball.vy = INITIAL_VELOCITY * (rand() % 2 == 0 ? 1 : -1); // Random initial vertical velocity
    ball.running = 1; // Set running flag

    pthread_t updater_thread, render_thread;

    // Create threads for updating and rendering
    pthread_create(&updater_thread, NULL, update_ball, NULL);
    pthread_create(&render_thread, NULL, render, NULL);

    // Run for a specified duration or until interrupted
    sleep(10); // Let the simulation run for 10 seconds

    // Stop the simulation
    ball.running = 0;

    // Join threads
    pthread_join(updater_thread, NULL);
    pthread_join(render_thread, NULL);

    printf("Simulation finished.\n");
    return 0;
}