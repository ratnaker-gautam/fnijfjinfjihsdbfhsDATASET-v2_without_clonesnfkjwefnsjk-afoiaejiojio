//Gemma-7B DATASET v1.0 Category: Breakout Game Clone ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 10
#define HEIGHT 10

typedef struct Cell {
    int x;
    int y;
    int state;
} Cell;

Cell cells[WIDTH * HEIGHT];

void draw_board() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            switch (cells[x * HEIGHT + y].state) {
                case 0:
                    printf(" ");
                    break;
                case 1:
                    printf("O");
                    break;
                case 2:
                    printf("X");
                    break;
            }
        }
        printf("\n");
    }
}

int main() {
    // Initialize the cells
    for (int i = 0; i < WIDTH * HEIGHT; i++) {
        cells[i].x = i % WIDTH;
        cells[i].y = i / WIDTH;
        cells[i].state = 0;
    }

    // Game loop
    int game_state = 0;
    while (game_state != 3) {
        // Get the player's move
        int move_x;
        int move_y;

        // Validate the move
        if (move_x < 0 || move_x >= WIDTH || move_y < 0 || move_y >= HEIGHT) {
            printf("Invalid move.\n");
            continue;
        }

        // Check if the move is valid
        if (cells[move_x * HEIGHT + move_y].state != 0) {
            printf("Move already made.\n");
            continue;
        }

        // Make the move
        cells[move_x * HEIGHT + move_y].state = 1;

        // Draw the board
        draw_board();

        // Check if the player has won
        if (cells[0].state == 1) {
            game_state = 1;
        } else if (cells[WIDTH * HEIGHT - 1].state == 1) {
            game_state = 2;
        }

        // Prompt the player to make the next move
        printf("Enter your next move (x, y): ");
    }

    // Game over
    draw_board();
    printf("Game over.\n");

    return 0;
}