//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 30
#define NEIGHBOR_COUNT 8

// Define the board
int board[HEIGHT][WIDTH];

// Initialize the board with random live cells
void init_board() {
    srand(time(NULL));
    int count = 0;
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            board[y][x] = rand() % 2;
            count += board[y][x];
        }
    }
    printf("Initialized board with %d live cells.\n", count);
}

// Print the board
void print_board() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf("%c", board[y][x]? '#' : '.');
        }
        printf("\n");
    }
}

// Count live neighbors of a cell
int count_live_neighbors(int x, int y) {
    int count = 0;
    for (int dy = -1; dy <= 1; dy++) {
        for (int dx = -1; dx <= 1; dx++) {
            if (dx == 0 && dy == 0)
                continue;
            int nx = x + dx;
            int ny = y + dy;
            if (nx >= 0 && nx < WIDTH && ny >= 0 && ny < HEIGHT) {
                count += board[ny][nx];
            }
        }
    }
    return count;
}

// Update the board
void update_board() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int live_neighbors = count_live_neighbors(x, y);
            if (board[y][x] == 1 && (live_neighbors < 2 || live_neighbors > 3)) {
                board[y][x] = 0;
            } else if (board[y][x] == 0 && live_neighbors == 3) {
                board[y][x] = 1;
            }
        }
    }
}

// Main function
int main() {
    init_board();
    print_board();

    int iterations = 0;
    while (iterations < 100) {
        update_board();
        print_board();
        iterations++;
        usleep(100000);
    }

    return 0;
}