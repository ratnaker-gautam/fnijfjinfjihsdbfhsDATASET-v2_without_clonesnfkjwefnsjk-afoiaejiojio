//GEMINI-pro DATASET v1.0 Category: Procedural Space Adventure ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 24

// Starfield
typedef struct {
    int x, y;
    char c;
} Star;

Star stars[100];

// Player ship
typedef struct {
    int x, y;
    int dx, dy;
} Ship;

Ship ship;

// Initialize starfield
void init_stars() {
    for (int i = 0; i < 100; i++) {
        stars[i].x = rand() % WIDTH;
        stars[i].y = rand() % HEIGHT;
        stars[i].c = '*';
    }
}

// Initialize player ship
void init_ship() {
    ship.x = WIDTH / 2;
    ship.y = HEIGHT / 2;
    ship.dx = 0;
    ship.dy = 0;
}

// Draw starfield
void draw_stars() {
    for (int i = 0; i < 100; i++) {
        printf("%c", stars[i].c);
    }
}

// Draw player ship
void draw_ship() {
    printf("@");
}

// Update player ship position
void update_ship() {
    ship.x += ship.dx;
    ship.y += ship.dy;

    // Wrap around edges
    if (ship.x < 0) ship.x = WIDTH - 1;
    if (ship.x >= WIDTH) ship.x = 0;
    if (ship.y < 0) ship.y = HEIGHT - 1;
    if (ship.y >= HEIGHT) ship.y = 0;
}

// Main game loop
int main() {
    // Initialize random number generator
    srand(time(NULL));

    // Initialize starfield and player ship
    init_stars();
    init_ship();

    // Main game loop
    while (1) {
        // Clear screen
        printf("\033[2J");

        // Draw starfield
        draw_stars();

        // Draw player ship
        draw_ship();

        // Update player ship position
        update_ship();

        // Sleep for a bit
        usleep(100000);
    }

    return 0;
}