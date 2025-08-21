//GEMINI-pro DATASET v1.0 Category: Game ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Constants
#define WIDTH  80
#define HEIGHT 25
#define MAX_ASTEROIDS 10

// Data structures
struct Asteroid {
    int x;
    int y;
    int dx;
    int dy;
};

// Global variables
struct Asteroid asteroids[MAX_ASTEROIDS];
int num_asteroids;

// Functions
void setup_asteroids();
void move_asteroids();
void draw_asteroids();
void check_collisions();
void handle_input();
void draw_border();

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Setup the asteroids
    setup_asteroids();

    // Game loop
    while (1) {
        // Handle input
        handle_input();

        // Move the asteroids
        move_asteroids();

        // Check for collisions
        check_collisions();

        // Draw the asteroids
        draw_asteroids();

        // Draw the border
        draw_border();
    }

    return 0;
}

void setup_asteroids() {
    // Reset the number of asteroids
    num_asteroids = 0;

    // Create 10 asteroids
    for (int i = 0; i < MAX_ASTEROIDS; i++) {
        // Get a random position for the asteroid
        asteroids[i].x = rand() % WIDTH;
        asteroids[i].y = rand() % HEIGHT;

        // Get a random direction and speed for the asteroid
        asteroids[i].dx = (rand() % 3) - 1;
        asteroids[i].dy = (rand() % 3) - 1;
    }
}

void move_asteroids() {
    // Move each asteroid
    for (int i = 0; i < num_asteroids; i++) {
        asteroids[i].x += asteroids[i].dx;
        asteroids[i].y += asteroids[i].dy;

        // Wrap the asteroids around the screen
        if (asteroids[i].x < 0) {
            asteroids[i].x = WIDTH - 1;
        } else if (asteroids[i].x >= WIDTH) {
            asteroids[i].x = 0;
        }

        if (asteroids[i].y < 0) {
            asteroids[i].y = HEIGHT - 1;
        } else if (asteroids[i].y >= HEIGHT) {
            asteroids[i].y = 0;
        }
    }
}

void draw_asteroids() {
    // Draw each asteroid
    for (int i = 0; i < num_asteroids; i++) {
        printf("o");
    }
}

void check_collisions() {
    // Check for collisions between the asteroids
    for (int i = 0; i < num_asteroids; i++) {
        for (int j = i + 1; j < num_asteroids; j++) {
            if (asteroids[i].x == asteroids[j].x && asteroids[i].y == asteroids[j].y) {
                // The asteroids have collided, so destroy them both
                num_asteroids -= 2;
                asteroids[i] = asteroids[num_asteroids];
                asteroids[j] = asteroids[num_asteroids - 1];

                // Break out of the inner loop
                break;
            }
        }
    }
}

void handle_input() {
    // Get input from the user
    char input = getchar();

    // Quit the game if the user presses 'q'
    if (input == 'q') {
        exit(0);
    }
}

void draw_border() {
    // Draw the top border
    for (int i = 0; i < WIDTH; i++) {
        printf("-");
    }

    // Draw the bottom border
    for (int i = 0; i < WIDTH; i++) {
        printf("-");
    }
}