//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

// Constants
#define GRAVITY 9.81
#define TIME_STEP 0.01
#define NUM_PARTICLES 5
#define WIDTH 80
#define HEIGHT 20

// Structure to hold the position and velocity of a particle
typedef struct {
    float x, y;
    float vx, vy;
} Particle;

// Function to initialize particles with random values
void init_particles(Particle particles[]) {
    for (int i = 0; i < NUM_PARTICLES; i++) {
        particles[i].x = rand() % WIDTH; // Random x position
        particles[i].y = rand() % HEIGHT; // Random y position
        particles[i].vx = (rand() % 100 - 50) / 50.0; // Random horizontal velocity
        particles[i].vy = (rand() % 100 - 50) / 50.0; // Random vertical velocity
    }
}

// Function to update particle positions
void update_particles(Particle particles[]) {
    for (int i = 0; i < NUM_PARTICLES; i++) {
        particles[i].vy -= GRAVITY * TIME_STEP; // Update vertical velocity with gravity
        particles[i].x += particles[i].vx * TIME_STEP; // Update x position
        particles[i].y += particles[i].vy * TIME_STEP; // Update y position

        // Bounce off walls
        if (particles[i].x < 0 || particles[i].x >= WIDTH) {
            particles[i].vx = -particles[i].vx; // Reverse horizontal velocity
        }

        // If hitting the ground
        if (particles[i].y < 0) {
            particles[i].y = 0; // Reset to ground level
            particles[i].vy = -particles[i].vy * 0.9; // Invert velocity with some energy loss
        }

        // If going off the top
        if (particles[i].y >= HEIGHT) {
            particles[i].y = HEIGHT - 1; // Keep within bounds
            particles[i].vy = 0; // Stop the particle
        }
    }
}

// Function to display particles on the terminal
void display_particles(Particle particles[]) {
    char screen[HEIGHT][WIDTH + 1];

    // Clear the screen
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            screen[i][j] = ' ';
        }
        screen[i][WIDTH] = '\0'; // Null-terminate string
    }

    // Place particles on the screen
    for (int i = 0; i < NUM_PARTICLES; i++) {
        int x = (int)particles[i].x;
        int y = (int)particles[i].y;

        if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
            screen[HEIGHT - 1 - y][x] = '*'; // Invert y for terminal display
        }
    }

    // Print the screen
    printf("\033[H\033[J"); // Clear the terminal
    for (int i = 0; i < HEIGHT; i++) {
        printf("%s\n", screen[i]);
    }
}

// Function to check if a character has been pressed
int kbhit() {
    struct termios oldt, newt;
    int oldf;

    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);

    int ch = getchar();

    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);

    if(ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }
    return 0;
}

// Main simulation function
int main() {
    Particle particles[NUM_PARTICLES];
    init_particles(particles); // Initialize particles

    while (1) {
        update_particles(particles); // Update particle positions
        display_particles(particles); // Display particles

        usleep(100000); // Sleep for a short time

        if (kbhit()) { // Check for keyboard hit
            char c = getchar(); // Read the character
            if (c == 'q' || c == 'Q') { // Quit on 'q'
                break;
            }
        }
    }

    return 0;
}