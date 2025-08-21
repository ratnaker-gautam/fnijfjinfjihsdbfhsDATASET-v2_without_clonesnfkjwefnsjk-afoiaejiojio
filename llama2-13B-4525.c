//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 800
#define HEIGHT 600

// Global variables
int generation = 0;
int lives[HEIGHT][WIDTH];

// Function declarations
void init();
void draw();
void update();
void gameOver();

int main() {
    init();

    while (1) {
        update();
        draw();

        if (generation == 100) {
            gameOver();
        }
    }

    return 0;
}

void init() {
    // Initialize the game board
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            lives[i][j] = 1;
        }
    }

    // Initialize the generation counter
    generation = 0;
}

void draw() {
    // Clear the screen
    system("cls");

    // Draw the game board
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (lives[i][j] == 1) {
                printf("| %d |", j);
            } else {
                printf("|   |");
            }
        }
        printf("\n");
    }
}

void update() {
    // Update the game board
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            // If the cell is alive and has two or three alive neighbors, leave it alive
            if (lives[i][j] == 1 && lives[i][j - 1] == 1 && lives[i][j + 1] == 1) {
                lives[i][j] = 1;
            } else {
                // If the cell is alive and has less than two alive neighbors, die
                if (lives[i][j] == 1 && lives[i][j - 1] == 0 && lives[i][j + 1] == 0) {
                    lives[i][j] = 0;
                }
            }
        }
    }

    // Increment the generation counter
    generation++;
}

void gameOver() {
    // Print the final game board
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%d ", lives[i][j]);
        }
        printf("\n");
    }

    // Ask the player if they want to play again
    printf("Do you want to play again? (y/n): ");
    char playAgain = getchar();

    if (playAgain == 'y') {
        init();
    } else {
        exit(0);
    }
}