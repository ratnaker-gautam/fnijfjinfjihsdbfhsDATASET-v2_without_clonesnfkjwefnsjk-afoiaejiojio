//Code Llama-13B DATASET v1.0 Category: Space Invaders Game Clone ; Style: light-weight
/*
 * Space Invaders Game Clone
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define constants
#define WIDTH 80
#define HEIGHT 25
#define SPEED 10
#define FPS 30

// Define structures
typedef struct {
    int x, y;
    char symbol;
} Sprite;

// Define functions
void draw_screen(void);
void draw_sprite(Sprite *sprite);
void move_sprite(Sprite *sprite);

// Define variables
Sprite invader;

int main() {
    // Set up the game
    invader.x = WIDTH / 2;
    invader.y = HEIGHT - 2;
    invader.symbol = 'I';

    // Start the game loop
    while (1) {
        // Draw the screen
        draw_screen();

        // Move the invader
        move_sprite(&invader);

        // Sleep for 1/FPS seconds
        usleep(1000000 / FPS);
    }

    return 0;
}

void draw_screen(void) {
    // Clear the screen
    system("clear");

    // Draw the invader
    draw_sprite(&invader);
}

void draw_sprite(Sprite *sprite) {
    // Draw the sprite at its current position
    printf("%c", sprite->symbol);
}

void move_sprite(Sprite *sprite) {
    // Move the sprite left or right at a constant speed
    if (sprite->x > WIDTH - 1 || sprite->x < 0) {
        sprite->x = (sprite->x > WIDTH - 1) ? 0 : WIDTH - 1;
    } else {
        sprite->x += SPEED;
    }
}