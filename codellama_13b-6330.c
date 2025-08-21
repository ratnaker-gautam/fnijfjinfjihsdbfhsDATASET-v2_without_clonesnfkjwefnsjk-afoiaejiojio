//Code Llama-13B DATASET v1.0 Category: Space Invaders Game Clone ; Style: Ken Thompson
/*
 * Space Invaders Game Clone
 * By Ken Thompson
 *
 * A simple game clone of the classic Space Invaders game
 * using the C programming language.
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 24
#define SPACESHIP_WIDTH 20
#define SPACESHIP_HEIGHT 5
#define INVADER_WIDTH 10
#define INVADER_HEIGHT 5
#define SPACESHIP_X 40
#define SPACESHIP_Y 20
#define INVADER_X 20
#define INVADER_Y 10

// Function prototypes
void draw_spaceship(int x, int y);
void draw_invader(int x, int y);
void move_invaders(int *invader_x, int *invader_y);
void shoot_spaceship();

// Main function
int main() {
    // Initialize the game
    srand(time(NULL));
    int invader_x[5];
    int invader_y[5];
    for (int i = 0; i < 5; i++) {
        invader_x[i] = INVADER_X + i * INVADER_WIDTH;
        invader_y[i] = INVADER_Y;
    }
    int spaceship_x = SPACESHIP_X;
    int spaceship_y = SPACESHIP_Y;
    int score = 0;

    // Game loop
    while (1) {
        // Draw the game board
        system("clear");
        for (int i = 0; i < WIDTH; i++) {
            for (int j = 0; j < HEIGHT; j++) {
                if (i == spaceship_x && j == spaceship_y) {
                    printf("X");
                } else if (i == invader_x[0] && j == invader_y[0]) {
                    printf("I");
                } else if (i == invader_x[1] && j == invader_y[1]) {
                    printf("I");
                } else if (i == invader_x[2] && j == invader_y[2]) {
                    printf("I");
                } else if (i == invader_x[3] && j == invader_y[3]) {
                    printf("I");
                } else if (i == invader_x[4] && j == invader_y[4]) {
                    printf("I");
                } else {
                    printf(" ");
                }
            }
            printf("\n");
        }
        printf("Score: %d\n", score);

        // Get user input
        char input = getchar();

        // Move the invaders
        move_invaders(invader_x, invader_y);

        // Shoot the spaceship
        shoot_spaceship();

        // Check for collisions
        for (int i = 0; i < 5; i++) {
            if (spaceship_x == invader_x[i] && spaceship_y == invader_y[i]) {
                printf("Game over!\n");
                return 0;
            }
        }

        // Update the score
        score++;
    }

    return 0;
}

// Function definitions
void draw_spaceship(int x, int y) {
    for (int i = 0; i < SPACESHIP_WIDTH; i++) {
        for (int j = 0; j < SPACESHIP_HEIGHT; j++) {
            if (i == 0 && j == 0) {
                printf("X");
            } else if (i == SPACESHIP_WIDTH - 1 && j == SPACESHIP_HEIGHT - 1) {
                printf("X");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void draw_invader(int x, int y) {
    for (int i = 0; i < INVADER_WIDTH; i++) {
        for (int j = 0; j < INVADER_HEIGHT; j++) {
            if (i == 0 && j == 0) {
                printf("I");
            } else if (i == INVADER_WIDTH - 1 && j == INVADER_HEIGHT - 1) {
                printf("I");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void move_invaders(int *invader_x, int *invader_y) {
    for (int i = 0; i < 5; i++) {
        if (invader_x[i] == INVADER_X + i * INVADER_WIDTH) {
            invader_y[i]++;
        } else {
            invader_x[i] += rand() % 2 == 0 ? 1 : -1;
        }
    }
}

void shoot_spaceship() {
    int spaceship_x = SPACESHIP_X;
    int spaceship_y = SPACESHIP_Y;
    int invader_x[5];
    int invader_y[5];
    for (int i = 0; i < 5; i++) {
        invader_x[i] = INVADER_X + i * INVADER_WIDTH;
        invader_y[i] = INVADER_Y;
    }
    char input = getchar();
    switch (input) {
        case 'w':
            spaceship_y--;
            break;
        case 's':
            spaceship_y++;
            break;
        case 'a':
            spaceship_x--;
            break;
        case 'd':
            spaceship_x++;
            break;
    }
}