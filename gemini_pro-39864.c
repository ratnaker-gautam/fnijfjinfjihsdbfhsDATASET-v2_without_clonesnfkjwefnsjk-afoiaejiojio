//GEMINI-pro DATASET v1.0 Category: Space Invaders Game Clone ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

#define SHIP_WIDTH 3
#define SHIP_HEIGHT 2

#define BULLET_WIDTH 1
#define BULLET_HEIGHT 2

#define INVADER_WIDTH 3
#define INVADER_HEIGHT 3

#define NUM_INVADERS 50

int main()
{
    // Seed the random number generator
    srand(time(NULL));

    // Create the game board
    char board[HEIGHT][WIDTH];
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            board[i][j] = ' ';
        }
    }

    // Create the player's ship
    int ship_x = WIDTH / 2 - SHIP_WIDTH / 2;
    int ship_y = HEIGHT - SHIP_HEIGHT;

    // Create the invaders
    int invader_x[NUM_INVADERS];
    int invader_y[NUM_INVADERS];
    for (int i = 0; i < NUM_INVADERS; i++) {
        invader_x[i] = rand() % (WIDTH - INVADER_WIDTH);
        invader_y[i] = rand() % (HEIGHT - INVADER_HEIGHT);
    }

    // Create the bullets
    int bullet_x[NUM_INVADERS];
    int bullet_y[NUM_INVADERS];
    for (int i = 0; i < NUM_INVADERS; i++) {
        bullet_x[i] = -1;
        bullet_y[i] = -1;
    }

    // Game loop
    while (1) {
        // Handle input
        char input;
        scanf("%c", &input);

        // Move the player's ship
        switch (input) {
            case 'a':
                if (ship_x > 0) {
                    ship_x--;
                }
                break;
            case 'd':
                if (ship_x < WIDTH - SHIP_WIDTH) {
                    ship_x++;
                }
                break;
            case 'w':
                if (ship_y > 0) {
                    ship_y--;
                }
                break;
            case 's':
                if (ship_y < HEIGHT - SHIP_HEIGHT) {
                    ship_y++;
                }
                break;
            case ' ':
                // Fire a bullet
                for (int i = 0; i < NUM_INVADERS; i++) {
                    if (bullet_x[i] == -1) {
                        bullet_x[i] = ship_x + SHIP_WIDTH / 2;
                        bullet_y[i] = ship_y - BULLET_HEIGHT;
                        break;
                    }
                }
                break;
        }

        // Move the invaders
        for (int i = 0; i < NUM_INVADERS; i++) {
            if (invader_x[i] < 0) {
                invader_x[i] = WIDTH - INVADER_WIDTH;
            } else if (invader_x[i] > WIDTH - INVADER_WIDTH) {
                invader_x[i] = 0;
            }

            invader_y[i]++;
        }

        // Move the bullets
        for (int i = 0; i < NUM_INVADERS; i++) {
            if (bullet_x[i] != -1) {
                if (bullet_y[i] > 0) {
                    bullet_y[i]--;
                } else {
                    bullet_x[i] = -1;
                    bullet_y[i] = -1;
                }
            }
        }

        // Check for collisions
        for (int i = 0; i < NUM_INVADERS; i++) {
            if (ship_x <= invader_x[i] && ship_x + SHIP_WIDTH >= invader_x[i] &&
                ship_y <= invader_y[i] && ship_y + SHIP_HEIGHT >= invader_y[i]) {
                printf("Game over!\n");
                return 0;
            }

            for (int j = 0; j < NUM_INVADERS; j++) {
                if (bullet_x[j] != -1) {
                    if (bullet_x[j] <= invader_x[i] && bullet_x[j] + BULLET_WIDTH >= invader_x[i] &&
                        bullet_y[j] <= invader_y[i] && bullet_y[j] + BULLET_HEIGHT >= invader_y[i]) {
                        invader_x[i] = rand() % (WIDTH - INVADER_WIDTH);
                        invader_y[i] = rand() % (HEIGHT - INVADER_HEIGHT);
                        bullet_x[i] = -1;
                        bullet_y[i] = -1;
                    }
                }
            }
        }

        // Draw the game board
        for (int i = 0; i < HEIGHT; i++) {
            for (int j = 0; j < WIDTH; j++) {
                if (ship_x <= j && ship_x + SHIP_WIDTH > j && ship_y <= i && ship_y + SHIP_HEIGHT > i) {
                    printf("^");
                } else if (bullet_x[i] != -1) {
                    printf("|");
                } else if (invader_x[i] <= j && invader_x[i] + INVADER_WIDTH > j && invader_y[i] <= i && invader_y[i] + INVADER_HEIGHT > i) {
                    printf("O");
                } else {
                    printf(" ");
                }
            }
            printf("\n");
        }
    }

    return 0;
}