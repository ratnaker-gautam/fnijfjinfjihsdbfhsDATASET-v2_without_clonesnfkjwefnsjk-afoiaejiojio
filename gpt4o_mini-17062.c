//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <unistd.h>

#define G 9.81
#define TIME_STEP 0.01
#define NUM_PARTICLES 50
#define WINDOW_WIDTH 100
#define WINDOW_HEIGHT 50

typedef struct {
    double x, y;
    double vx, vy;
} Particle;

Particle particles[NUM_PARTICLES];

void initialize_particles() {
    for(int i = 0; i < NUM_PARTICLES; i++) {
        particles[i].x = rand() % WINDOW_WIDTH;
        particles[i].y = rand() % WINDOW_HEIGHT;
        particles[i].vx = ((rand() % 10) - 5) / 10.0; // Random x velocity between -0.5 and 0.5
        particles[i].vy = ((rand() % 10) - 5) / 10.0; // Random y velocity between -0.5 and 0.5
    }
}

void update_particles() {
    for(int i = 0; i < NUM_PARTICLES; i++) {
        particles[i].x += particles[i].vx * TIME_STEP;
        particles[i].y += particles[i].vy * TIME_STEP;
        particles[i].vy -= G * TIME_STEP; // Gravity effect
        
        if(particles[i].y < 0) {
            particles[i].y = 0;  // Handle ground collision
            particles[i].vy *= -0.5; // Bounce effect with energy loss
        }
        
        if(particles[i].x < 0 || particles[i].x >= WINDOW_WIDTH) {
            particles[i].vx *= -1; // Bounce off left/right walls
        }
    }
}

void printWindow() {
    char grid[WINDOW_HEIGHT][WINDOW_WIDTH];
    
    for(int h = 0; h < WINDOW_HEIGHT; h++) {
        for(int w = 0; w < WINDOW_WIDTH; w++) {
            grid[h][w] = ' ';
        }
    }
    
    for(int i = 0; i < NUM_PARTICLES; i++) {
        int px = (int)particles[i].x;
        int py = (int)particles[i].y;
        if(px >= 0 && px < WINDOW_WIDTH && py >= 0 && py < WINDOW_HEIGHT) {
            grid[WINDOW_HEIGHT - 1 - py][px] = '*';
        }
    }
    
    for(int h = WINDOW_HEIGHT - 1; h >= 0; h--) {
        for(int w = 0; w < WINDOW_WIDTH; w++) {
            printf("%c", grid[h][w]);
        }
        printf("\n");
    }
    printf("\n\n");
}

void clear_console() {
    #ifdef __linux__
        system("clear");
    #else
        system("cls");
    #endif
}

int main() {
    srand(time(NULL));
    initialize_particles();
    
    while (1) {
        clear_console();
        update_particles();
        printWindow();
        usleep(100000); // Sleep for 0.1 seconds
    }
    
    return 0;
}