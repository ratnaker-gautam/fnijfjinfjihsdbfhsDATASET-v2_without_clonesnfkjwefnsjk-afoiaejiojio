//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define WIDTH 20
#define HEIGHT 20
#define GENERATIONS 100

void initialize_board(int board[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            board[y][x] = rand() % 2;  // Randomly initialize cells
        }
    }
}

void print_board(int board[HEIGHT][WIDTH]) {
    system("clear");  // Clear the terminal screen

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf(board[y][x] ? "■ " : "□ ");
        }
        printf("\n");
    }
}

int count_neighbors(int board[HEIGHT][WIDTH], int y, int x) {
    int count = 0;

    for (int dy = -1; dy <= 1; dy++) {
        for (int dx = -1; dx <= 1; dx++) {
            if (dy == 0 && dx == 0) {
                continue; // Skip the current cell
            }
            
            int ny = (y + dy + HEIGHT) % HEIGHT;
            int nx = (x + dx + WIDTH) % WIDTH;

            count += board[ny][nx];
        }
    }
    return count;
}

void update_board(int current[HEIGHT][WIDTH], int next[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int neighbors = count_neighbors(current, y, x);

            if (current[y][x] == 1) {
                if (neighbors < 2 || neighbors > 3) {
                    next[y][x] = 0;  // Cell dies
                } else {
                    next[y][x] = 1;  // Cell lives
                }
            } else {
                if (neighbors == 3) {
                    next[y][x] = 1;  // Cell comes to life
                } else {
                    next[y][x] = 0;  // Cell remains dead
                }
            }
        }
    }
}

int main() {
    int current[HEIGHT][WIDTH];
    int next[HEIGHT][WIDTH];
    
    srand(time(NULL));
    initialize_board(current);

    for (int generation = 0; generation < GENERATIONS; generation++) {
        print_board(current);
        update_board(current, next);

        // Swap current and next
        memcpy(current, next, sizeof(current));
        usleep(100000);  // Sleep for 100 milliseconds
    }

    return 0;
}