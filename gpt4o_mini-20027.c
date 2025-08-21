//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define WIDTH 20
#define HEIGHT 10
#define ALIVE 'O'
#define DEAD ' '

void initialize_board(char board[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            board[i][j] = DEAD;
        }
    }

    // Randomly place some initial living cells
    int initial_cells = 30;
    for (int i = 0; i < initial_cells; i++) {
        int x = rand() % HEIGHT;
        int y = rand() % WIDTH;
        board[x][y] = ALIVE;
    }
}

void print_board(char board[HEIGHT][WIDTH]) {
    printf("\033[H\033[J"); // Clear screen
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
    printf("Press Ctrl+C to exit...\n");
}

int count_alive_neighbors(char board[HEIGHT][WIDTH], int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) continue; // Skip the cell itself
            int ni = x + i;
            int nj = y + j;

            if (ni >= 0 && ni < HEIGHT && nj >= 0 && nj < WIDTH) {
                if (board[ni][nj] == ALIVE) {
                    count++;
                }
            }
        }
    }
    return count;
}

void update_board(char board[HEIGHT][WIDTH]) {
    char new_board[HEIGHT][WIDTH];

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int alive_neighbors = count_alive_neighbors(board, i, j);
            if (board[i][j] == ALIVE) {
                if (alive_neighbors < 2 || alive_neighbors > 3) {
                    new_board[i][j] = DEAD; // Die
                } else {
                    new_board[i][j] = ALIVE; // Live on
                }
            } else {
                if (alive_neighbors == 3) {
                    new_board[i][j] = ALIVE; // Reproduce
                } else {
                    new_board[i][j] = DEAD; // Stay dead
                }
            }
        }
    }

    memcpy(board, new_board, HEIGHT * WIDTH * sizeof(char));
}

int main() {
    char board[HEIGHT][WIDTH];
    srand(time(NULL));
    initialize_board(board);

    printf("The Game of Life: A Sherlock Holmes Mystery\n");
    printf("As the great detective would observe, \"Every action has its consequences...\"\n");

    while (1) {
        print_board(board);
        update_board(board);
        usleep(300000); // Sleep for 300 milliseconds
    }

    return 0;
}