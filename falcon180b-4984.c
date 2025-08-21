//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 100
#define HEIGHT 100
#define BOARD_SIZE (WIDTH * HEIGHT)

// Define the board
int board[BOARD_SIZE];

// Initialize the board with random values
void init_board() {
    srand(time(0));
    for (int i = 0; i < BOARD_SIZE; i++) {
        board[i] = rand() % 2;
    }
}

// Print the board
void print_board() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf("%d ", board[y * WIDTH + x]);
        }
        printf("\n");
    }
}

// Get the number of live neighbors around a cell
int count_neighbors(int x, int y) {
    int count = 0;

    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            int nx = x + i;
            int ny = y + j;

            if (nx >= 0 && nx < WIDTH && ny >= 0 && ny < HEIGHT) {
                count += board[ny * WIDTH + nx];
            }
        }
    }

    return count;
}

// Update the board
void update_board() {
    int new_board[BOARD_SIZE];

    for (int i = 0; i < BOARD_SIZE; i++) {
        int x = i % WIDTH;
        int y = i / WIDTH;
        int neighbors = count_neighbors(x, y);

        if (board[i] == 1 && (neighbors < 2 || neighbors > 3)) {
            new_board[i] = 0;
        } else if (board[i] == 0 && neighbors == 3) {
            new_board[i] = 1;
        } else {
            new_board[i] = board[i];
        }
    }

    for (int i = 0; i < BOARD_SIZE; i++) {
        board[i] = new_board[i];
    }
}

// Main function
int main() {
    init_board();

    while (1) {
        print_board();
        update_board();
        usleep(100000); // Sleep for 100ms
    }

    return 0;
}