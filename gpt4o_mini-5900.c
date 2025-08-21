//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h> // For sleep function
#include <time.h>   // For random seed

#define PI 3.14159
#define MAX_BALLS 5
#define SIMULATION_TIME 50 // In seconds

typedef struct {
    float x;       // x position
    float y;       // y position
    float vx;      // velocity along x
    float vy;      // velocity along y
    float radius;  // of course, they have a radius!
    char *name;    // Give them a name!
} Ball;

void print_position(Ball *ball) {
    printf("%s is at position (%.2f, %.2f)\n", ball->name, ball->x, ball->y);
}

void update_ball_position(Ball *ball) {
    ball->x += ball->vx;
    ball->y += ball->vy;

    // Bounce off the walls like a rubber chicken!
    if (ball->x <= 0 || ball->x >= 80) {
        ball->vx = -ball->vx; // Reverse velocity
        printf("%s hit a wall and is now like, 'Whoops!'\n", ball->name);
    }
    if (ball->y <= 0 || ball->y >= 20) {
        ball->vy = -ball->vy; // Reverse velocity
        printf("%s hit the ground and is like, 'Ouch!'\n", ball->name);
    }
}

void display_balls(Ball balls[], int count) {
    printf("\n");
    for (int y = 20; y >= 0; y--) {
        for (int x = 0; x <= 80; x++) {
            int found = 0;
            for (int i = 0; i < count; i++) {
                if ((int)(balls[i].x) == x && (int)(balls[i].y) == y) {
                    printf("%s", balls[i].name); // Show the ball's name!
                    found = 1;
                    break;
                }
            }
            if (!found) {
                printf(".");
            }
        }
        printf("\n");
    }
    printf("\n");
}

void initialize_balls(Ball balls[], int count) {
    const char *names[] = {"Bob", "Alice", "Charlie", "Daisy", "Eve"};
    
    for (int i = 0; i < count; i++) {
        balls[i].x = rand() % 80; // random x position
        balls[i].y = rand() % 20; // random y position
        balls[i].vx = (rand() % 5) + 1; // random velocity
        balls[i].vy = (rand() % 5) + 1; // random velocity
        balls[i].radius = 1.0; // Just a small radius to keep things cozy!
        balls[i].name = (char *)names[i % 5]; // Make them take turns!
    }
}

int main() {
    srand(time(0)); // Seed the random number generator

    Ball balls[MAX_BALLS];
    initialize_balls(balls, MAX_BALLS);

    for (int t = 0; t < SIMULATION_TIME; t++) {
        printf("Time: %d seconds\n", t);
        display_balls(balls, MAX_BALLS);

        for (int i = 0; i < MAX_BALLS; i++) {
            update_ball_position(&balls[i]);
            print_position(&balls[i]);
        }
        
        sleep(1); // Wait for 1 second to simulate time
    }

    printf("The end of the world (but only for this simulation)!\n");

    return 0;
}