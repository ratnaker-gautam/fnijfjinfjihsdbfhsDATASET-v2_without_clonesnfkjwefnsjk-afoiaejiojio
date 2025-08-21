//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define WIDTH 40
#define HEIGHT 20
#define G 0.1  // Gravitational constant
#define TIME_STEP 0.1  // Time increment for each frame

typedef struct {
    float x, y;  // Position
    float vx, vy;  // Velocity
    float mass;  // Mass of the object
} Body;

void initialize_body(Body *b, float x, float y, float vx, float vy, float mass) {
    b->x = x;
    b->y = y;
    b->vx = vx;
    b->vy = vy;
    b->mass = mass;
}

void update_position(Body *b) {
    b->x += b->vx * TIME_STEP;
    b->y += b->vy * TIME_STEP;
}

void apply_gravity(Body *b1, Body *b2) {
    float dx = b2->x - b1->x;
    float dy = b2->y - b1->y;
    float distance = sqrt(dx * dx + dy * dy);
    
    if (distance == 0) return;  // Avoid division by zero

    float force = G * (b1->mass * b2->mass) / (distance * distance);
    float fx = force * (dx / distance);
    float fy = force * (dy / distance);

    b1->vx += fx / b1->mass * TIME_STEP;
    b1->vy += fy / b1->mass * TIME_STEP;
}

void draw_bodies(Body *b1, Body *b2) {
    char screen[HEIGHT][WIDTH + 1];  // +1 for null-termination
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            screen[i][j] = ' ';
        }
        screen[i][WIDTH] = '\0';  // Null-terminate each row
    }

    int x1 = (int)b1->x;
    int y1 = (int)b1->y;
    int x2 = (int)b2->x;
    int y2 = (int)b2->y;

    if (x1 >= 0 && x1 < WIDTH && y1 >= 0 && y1 < HEIGHT) {
        screen[y1][x1] = 'O';  // Draw body 1
    }
    if (x2 >= 0 && x2 < WIDTH && y2 >= 0 && y2 < HEIGHT) {
        screen[y2][x2] = 'X';  // Draw body 2
    }

    printf("\033[H\033[J"); // Clear screen
    for (int i = 0; i < HEIGHT; ++i) {
        printf("%s\n", screen[i]);
    }
}

int main() {
    Body body1, body2;
    initialize_body(&body1, 10, 10, 0.5, 0.0, 1.0);  // Body 1
    initialize_body(&body2, 30, 15, -0.3, 0.0, 1.5);  // Body 2

    for (int frame = 0; frame < 100; ++frame) {
        apply_gravity(&body1, &body2);
        update_position(&body1);
        update_position(&body2);
        
        draw_bodies(&body1, &body2);
        usleep(100000);  // Sleep for 100ms
    }

    return 0;
}