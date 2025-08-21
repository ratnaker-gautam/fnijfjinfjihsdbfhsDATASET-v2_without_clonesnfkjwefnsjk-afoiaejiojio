//GEMINI-pro DATASET v1.0 Category: Procedural Space Adventure ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

// Star field
char starfield[HEIGHT][WIDTH];

// Player's ship position
int ship_x, ship_y;

// Main game loop
int main() {
    // Initialize random number generator
    srand(time(NULL));

    // Generate star field
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            starfield[y][x] = (rand() % 100 < 5) ? '*' : ' ';
        }
    }

    // Place player's ship in the center of the screen
    ship_x = WIDTH / 2;
    ship_y = HEIGHT / 2;

    // Game loop
    while (1) {
        // Handle input
        char input = getchar();
        switch (input) {
            case 'w':
                ship_y--;
                break;
            case 'a':
                ship_x--;
                break;
            case 's':
                ship_y++;
                break;
            case 'd':
                ship_x++;
                break;
            case 'q':
                exit(0);
        }

        // Clear the screen
        printf("\033[2J");

        // Draw the star field
        for (int y = 0; y < HEIGHT; y++) {
            for (int x = 0; x < WIDTH; x++) {
                printf("%c", starfield[y][x]);
            }
            printf("\n");
        }

        // Draw the player's ship
        printf("\033[%d;%dH^", ship_y, ship_x);

        // Sleep for a bit
        usleep(100000);
    }

    return 0;
}