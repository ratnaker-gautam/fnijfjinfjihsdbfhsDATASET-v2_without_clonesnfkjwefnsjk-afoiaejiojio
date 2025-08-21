//Falcon2-11B DATASET v1.0 Category: Game of Life ; Style: automated
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WIDTH 100
#define MAX_HEIGHT 100
#define BOARD_SIZE (MAX_WIDTH * MAX_HEIGHT)

typedef struct {
    int x;
    int y;
} coord;

bool is_alive(int state) {
    return state == 1;
}

void next_state(int* board, coord* position) {
    int neighbours = 0;
    int x = position->x;
    int y = position->y;

    // Count neighbours
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            int new_x = x + i;
            int new_y = y + j;

            if (new_x >= 0 && new_x < MAX_WIDTH && new_y >= 0 && new_y < MAX_HEIGHT) {
                if (is_alive(board[new_y * MAX_WIDTH + new_x])) {
                    neighbours++;
                }
            }
        }
    }

    // Update state based on number of neighbours
    if (is_alive(board[y * MAX_WIDTH + x])) {
        if (neighbours < 2 || neighbours > 3) {
            board[y * MAX_WIDTH + x] = 0;
        } else {
            board[y * MAX_WIDTH + x] = 1;
        }
    } else {
        if (neighbours == 3) {
            board[y * MAX_WIDTH + x] = 1;
        }
    }
}

int main() {
    int board[BOARD_SIZE] = {0};
    srand(time(NULL));

    // Generate initial state
    for (int y = 0; y < MAX_HEIGHT; y++) {
        for (int x = 0; x < MAX_WIDTH; x++) {
            board[y * MAX_WIDTH + x] = rand() % 2 == 0;
        }
    }

    coord current_position = {0, 0};
    bool game_over = false;
    while (!game_over) {
        // Print current state
        for (int y = 0; y < MAX_HEIGHT; y++) {
            for (int x = 0; x < MAX_WIDTH; x++) {
                printf("%d ", is_alive(board[y * MAX_WIDTH + x]));
            }
            printf("\n");
        }
        printf("\n");

        // Move to next position
        current_position.x = (current_position.x + 1) % MAX_WIDTH;
        current_position.y = (current_position.y + 1) % MAX_HEIGHT;

        // Update state
        next_state(board, &current_position);

        // Check for game over
        for (int y = 0; y < MAX_HEIGHT; y++) {
            for (int x = 0; x < MAX_WIDTH; x++) {
                if (is_alive(board[y * MAX_WIDTH + x])) {
                    continue;
                } else {
                    game_over = true;
                    break;
                }
            }
            if (game_over) {
                break;
            }
        }
    }

    return 0;
}