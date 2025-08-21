//GEMINI-pro DATASET v1.0 Category: Pac-Man Game Clone ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 28
#define HEIGHT 31

#define WALL '#'
#define PACMAN 'O'
#define GHOST 'G'
#define FOOD '.'

int main() {
    srand(time(NULL));

    // Create the game board
    char board[HEIGHT][WIDTH];
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == 0 || i == HEIGHT - 1 || j == 0 || j == WIDTH - 1) {
                board[i][j] = WALL;
            } else {
                board[i][j] = FOOD;
            }
        }
    }

    // Place Pac-Man in the center of the board
    int pacman_x = WIDTH / 2;
    int pacman_y = HEIGHT / 2;
    board[pacman_y][pacman_x] = PACMAN;

    // Place the ghosts randomly on the board
    int num_ghosts = 4;
    int ghosts_x[num_ghosts];
    int ghosts_y[num_ghosts];
    for (int i = 0; i < num_ghosts; i++) {
        ghosts_x[i] = rand() % (WIDTH - 2) + 1;
        ghosts_y[i] = rand() % (HEIGHT - 2) + 1;
        board[ghosts_y[i]][ghosts_x[i]] = GHOST;
    }

    // Game loop
    int game_over = 0;
    while (!game_over) {
        // Get input from the user
        char input = getchar();

        // Move Pac-Man
        switch (input) {
            case 'w':
                if (board[pacman_y - 1][pacman_x] != WALL) {
                    board[pacman_y][pacman_x] = FOOD;
                    pacman_y -= 1;
                    board[pacman_y][pacman_x] = PACMAN;
                }
                break;
            case 'a':
                if (board[pacman_y][pacman_x - 1] != WALL) {
                    board[pacman_y][pacman_x] = FOOD;
                    pacman_x -= 1;
                    board[pacman_y][pacman_x] = PACMAN;
                }
                break;
            case 's':
                if (board[pacman_y + 1][pacman_x] != WALL) {
                    board[pacman_y][pacman_x] = FOOD;
                    pacman_y += 1;
                    board[pacman_y][pacman_x] = PACMAN;
                }
                break;
            case 'd':
                if (board[pacman_y][pacman_x + 1] != WALL) {
                    board[pacman_y][pacman_x] = FOOD;
                    pacman_x += 1;
                    board[pacman_y][pacman_x] = PACMAN;
                }
                break;
        }

        // Move the ghosts
        for (int i = 0; i < num_ghosts; i++) {
            int dx = rand() % 3 - 1;
            int dy = rand() % 3 - 1;
            if (board[ghosts_y[i] + dy][ghosts_x[i] + dx] != WALL) {
                board[ghosts_y[i]][ghosts_x[i]] = FOOD;
                ghosts_y[i] += dy;
                ghosts_x[i] += dx;
                board[ghosts_y[i]][ghosts_x[i]] = GHOST;
            }
        }

        // Check for collisions
        for (int i = 0; i < num_ghosts; i++) {
            if (ghosts_x[i] == pacman_x && ghosts_y[i] == pacman_y) {
                game_over = 1;
            }
        }

        // Print the game board
        for (int i = 0; i < HEIGHT; i++) {
            for (int j = 0; j < WIDTH; j++) {
                printf("%c", board[i][j]);
            }
            printf("\n");
        }
    }

    // Game over
    printf("Game over!\n");

    return 0;
}