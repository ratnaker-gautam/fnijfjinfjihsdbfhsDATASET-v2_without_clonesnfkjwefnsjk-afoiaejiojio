//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 20

// Function prototypes
void initialize_board(int board[HEIGHT][WIDTH]);
void print_board(int board[HEIGHT][WIDTH]);
void update_board(int board[HEIGHT][WIDTH]);
int count_neighbors(int board[HEIGHT][WIDTH], int x, int y);

int main() {
    int board[HEIGHT][WIDTH];
    char command;

    // Initialize the random number generator
    srand(time(NULL));

    // Initialize the board with live and dead cells
    initialize_board(board);

    while (1) {
        // Print the current state of the board
        print_board(board);
        
        // Update the board based on the rules of the Game of Life
        update_board(board);

        // Delay for a moment
        usleep(100000);

        // Pause after pressing 'p'
        if (getchar() == 'p') {
            printf("Paused. Press any key to continue...\n");
            getchar(); // Wait for user to press a key
        }
    }

    return 0;
}

// Function to initialize the board with random live and dead cells
void initialize_board(int board[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            board[y][x] = rand() % 2; // Randomly assign 0 (dead) or 1 (alive)
        }
    }
}

// Function to print the current state of the board to the console
void print_board(int board[HEIGHT][WIDTH]) {
    system("clear"); // Clear the console for a fresh output
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (board[y][x]) {
                printf("■"); // Represent live cells
            } else {
                printf(" "); // Represent dead cells
            }
        }
        printf("\n");
    }
    printf("\nPress 'p' to pause.\n");
}

// Function to update the board based on the Game of Life rules
void update_board(int board[HEIGHT][WIDTH]) {
    int new_board[HEIGHT][WIDTH];

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int neighbors = count_neighbors(board, x, y);
            if (board[y][x]) {
                // Any live cell with two or three live neighbors survives
                new_board[y][x] = (neighbors == 2 || neighbors == 3) ? 1 : 0;
            } else {
                // Any dead cell with exactly three live neighbors becomes a live cell
                new_board[y][x] = (neighbors == 3) ? 1 : 0;
            }
        }
    }

    // Copy the new board back to the original board
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            board[y][x] = new_board[y][x];
        }
    }
}

// Function to count the alive neighbors of a cell
int count_neighbors(int board[HEIGHT][WIDTH], int x, int y) {
    int count = 0;

    for (int dy = -1; dy <= 1; dy++) {
        for (int dx = -1; dx <= 1; dx++) {
            if (dx == 0 && dy == 0) {
                continue; // Skip the cell itself
            }
            int nx = x + dx;
            int ny = y + dy;

            // Wrap around edges of the board
            if (nx < 0) nx += WIDTH;
            if (nx >= WIDTH) nx -= WIDTH;
            if (ny < 0) ny += HEIGHT;
            if (ny >= HEIGHT) ny -= HEIGHT;
            
            count += board[ny][nx];
        }
    }

    return count;
}