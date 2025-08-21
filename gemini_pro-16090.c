//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 80
#define HEIGHT 25
#define MAX_DROPS 1000

typedef struct {
    double x, y;
    double vx, vy;
} Drop;

int main() {
    // Initialize the weather simulation
    Drop drops[MAX_DROPS];
    int num_drops = 0;
    double gravity = 9.81;
    double wind = 0.0;
    double dt = 0.01;

    // Create some initial drops
    for (int i = 0; i < MAX_DROPS; i++) {
        drops[i].x = rand() % WIDTH;
        drops[i].y = rand() % HEIGHT;
        drops[i].vx = rand() % 10;
        drops[i].vy = rand() % 10;
    }

    // Run the weather simulation
    while (1) {
        // Update the drops
        for (int i = 0; i < num_drops; i++) {
            drops[i].x += drops[i].vx * dt;
            drops[i].y += drops[i].vy * dt;

            // Apply gravity
            drops[i].vy += gravity * dt;

            // Apply wind
            drops[i].vx += wind * dt;

            // Check if the drop has hit the ground
            if (drops[i].y > HEIGHT) {
                drops[i].y = HEIGHT;
                drops[i].vy = -drops[i].vy;
            }

            // Check if the drop has hit the left or right wall
            if (drops[i].x < 0 || drops[i].x > WIDTH) {
                drops[i].x = fmod(drops[i].x, WIDTH);
                drops[i].vx = -drops[i].vx;
            }
        }

        // Draw the weather simulation
        for (int i = 0; i < HEIGHT; i++) {
            for (int j = 0; j < WIDTH; j++) {
                int drop_count = 0;
                for (int k = 0; k < num_drops; k++) {
                    if (drops[k].x >= j && drops[k].x < j + 1 && drops[k].y >= i && drops[k].y < i + 1) {
                        drop_count++;
                    }
                }
                if (drop_count > 0) {
                    printf("*");
                } else {
                    printf(" ");
                }
            }
            printf("\n");
        }

        // Sleep for a bit
        usleep(100000);
    }

    return 0;
}