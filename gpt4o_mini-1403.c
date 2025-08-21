//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 20

void initialize_board(char board[HEIGHT][WIDTH]);
void print_board(char board[HEIGHT][WIDTH]);
void update_board(char board[HEIGHT][WIDTH]);
int count_neighbors(char board[HEIGHT][WIDTH], int x, int y);
void sleep_ms(int milliseconds);

int main() {
    char board[HEIGHT][WIDTH];

    initialize_board(board);

    while (1) {
        print_board(board);
        update_board(board);
        sleep_ms(200); // Sleep for 200 milliseconds
        system("clear"); // Clear the terminal
    }

    return 0;
}

void initialize_board(char board[HEIGHT][WIDTH]) {
    srand(time(NULL)); // Seed the random number generator

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            board[i][j] = (rand() % 2) ? '*' : ' '; // Randomly place live or dead cells
        }
    }
}

void print_board(char board[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", board[i][j]);
        }
        printf("\n");
    }
    printf("Press Ctrl+C to exit.\n");
}

void update_board(char board[HEIGHT][WIDTH]) {
    char new_board[HEIGHT][WIDTH];

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int neighbors = count_neighbors(board, i, j);

            if (board[i][j] == '*' && (neighbors < 2 || neighbors > 3)) {
                new_board[i][j] = ' '; // Cell dies
            } else if (board[i][j] == ' ' && neighbors == 3) {
                new_board[i][j] = '*'; // Cell becomes alive
            } else {
                new_board[i][j] = board[i][j]; // Stays the same
            }
        }
    }

    // Update board
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            board[i][j] = new_board[i][j];
        }
    }
}

int count_neighbors(char board[HEIGHT][WIDTH], int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) continue; // Skip the cell itself
            int neighbor_x = x + i;
            int neighbor_y = y + j;

            // Check boundaries
            if (neighbor_x >= 0 && neighbor_x < HEIGHT && neighbor_y >= 0 && neighbor_y < WIDTH) {
                if (board[neighbor_x][neighbor_y] == '*') {
                    count++;
                }
            }
        }
    }
    return count;
}

void sleep_ms(int milliseconds) {
    usleep(milliseconds * 1000); // usleep takes input in microseconds
}