//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h> // For sleep function
#include <string.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 20

typedef struct {
    int board[HEIGHT][WIDTH];
} GameOfLife;

void initialize(GameOfLife *game);
void print_board(GameOfLife *game);
void update_board(GameOfLife *game);
int count_neighbors(GameOfLife *game, int x, int y);
void clear_screen();

int main() {
    GameOfLife game;
    initialize(&game);

    while (1) {
        clear_screen();
        print_board(&game);
        update_board(&game);
        sleep(1); // wait for one second
    }

    return 0;
}

void initialize(GameOfLife *game) {
    srand(time(NULL));
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            game->board[i][j] = rand() % 2; // Randomly populate the board
        }
    }
}

void print_board(GameOfLife *game) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf(game->board[i][j] ? "🟩" : "⬜");
        }
        printf("\n");
    }
}

void update_board(GameOfLife *game) {
    int new_board[HEIGHT][WIDTH];
    memset(new_board, 0, sizeof(new_board));

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int neighbors = count_neighbors(game, i, j);
            if (game->board[i][j] == 1) {
                new_board[i][j] = (neighbors == 2 || neighbors == 3) ? 1 : 0; // Survival
            } else {
                new_board[i][j] = (neighbors == 3) ? 1 : 0; // Birth
            }
        }
    }

    memcpy(game->board, new_board, sizeof(game->board));
}

int count_neighbors(GameOfLife *game, int x, int y) {
    int count = 0;

    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) continue; // Skip the center cell
            int new_x = (x + i + HEIGHT) % HEIGHT; // Wrap around vertically
            int new_y = (y + j + WIDTH) % WIDTH; // Wrap around horizontally
            count += game->board[new_x][new_y];
        }
    }

    return count;
}

void clear_screen() {
    printf("\033[H\033[J"); // ANSI escape codes to clear the screen
}