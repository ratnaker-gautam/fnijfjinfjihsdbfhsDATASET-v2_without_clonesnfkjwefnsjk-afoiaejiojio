//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25
#define BOARD_SIZE (WIDTH * HEIGHT)
#define NUM_STATES 3

// Define the next state based on the current state
int next_state(int state) {
    if (state == 0) {
        return 1;
    } else if (state == 1) {
        return 0;
    } else {
        return state;
    }
}

// Print the current state of the game board
void print_board(int *board) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (board[i * WIDTH + j] == 1) {
                printf("X ");
            } else {
                printf("- ");
            }
        }
        printf("\n");
    }
}

// Initialize the game board with random cells
void init_board(int *board) {
    srand(time(NULL));
    for (int i = 0; i < BOARD_SIZE; i++) {
        board[i] = rand() % NUM_STATES;
    }
}

// Update the state of the game board
void update_board(int *board) {
    int new_board[BOARD_SIZE];
    for (int i = 0; i < BOARD_SIZE; i++) {
        int count = 0;
        for (int j = -1; j <= 1; j++) {
            for (int k = -1; k <= 1; k++) {
                int x = (i + j) % HEIGHT;
                int y = (i + k) % WIDTH;
                if (board[(x + HEIGHT) % HEIGHT * WIDTH + y + WIDTH] == 1) {
                    count++;
                }
            }
        }
        new_board[i] = next_state(board[i]) == 1? count == 2 || count == 3 : count == 3;
    }
    for (int i = 0; i < BOARD_SIZE; i++) {
        board[i] = new_board[i];
    }
}

// Main function
int main() {
    int board[BOARD_SIZE];
    init_board(board);

    while (1) {
        print_board(board);
        update_board(board);
        usleep(100000);
    }

    return 0;
}