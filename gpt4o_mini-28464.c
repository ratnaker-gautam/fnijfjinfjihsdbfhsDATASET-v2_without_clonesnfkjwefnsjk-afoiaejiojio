//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define WIDTH 50
#define HEIGHT 20
#define GRAVITY 0.1
#define TIME_STEP 0.1

typedef struct {
    double x, y; // Position
    double vx, vy; // Velocity
    char symbol; // Character to represent the object
} Object;

void initialize(Object *o, double x, double y, double vx, double vy, char symbol) {
    o->x = x;
    o->y = y;
    o->vx = vx;
    o->vy = vy;
    o->symbol = symbol;
}

void update(Object *o) {
    o->vx += 0; // No horizontal acceleration
    o->vy += GRAVITY; // Apply gravity to vertical velocity
    
    o->x += o->vx * TIME_STEP;
    o->y += o->vy * TIME_STEP;
}

void draw(Object *o) {
    int display[HEIGHT][WIDTH] = {0};
    
    // Clear previous position
    printf("\033[H\033[J"); // Clear terminal
    
    // Draw object
    if ((int)o->x >= 0 && (int)o->x < WIDTH && (int)o->y >= 0 && (int)o->y < HEIGHT) {
        display[(int)o->y][(int)o->x] = 1; // Set position
    }

    // Print the world
    for (int h = 0; h < HEIGHT; h++) {
        for (int w = 0; w < WIDTH; w++) {
            if (display[h][w]) {
                printf("%c", o->symbol);
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int main() {
    Object bob;
    double startX = WIDTH / 2.0;
    double startY = 1.0;
    double initialVx = 0.5; // Horizontal velocity
    double initialVy = 0.0;  // Initial vertical velocity
    char symbol = 'O';

    initialize(&bob, startX, startY, initialVx, initialVy, symbol);

    while (bob.y < HEIGHT) {
        update(&bob);
        draw(&bob);
        usleep(100000); // Sleep for 100 milliseconds
    }

    printf("Final position:\n");
    printf("x: %f, y: %f\n", bob.x, bob.y);

    return 0;
}