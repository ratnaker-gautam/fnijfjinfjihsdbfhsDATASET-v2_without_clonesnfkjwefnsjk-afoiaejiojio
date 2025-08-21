//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: shocked
#include <stdio.h>
#include <stdlib.h>

// Board dimensions
#define WIDTH 80
#define HEIGHT 25

// Cell states
#define ALIVE '*'
#define DEAD ' '

// Neighbor offsets
int dx[] = {-1, -1, -1, 0, 0, 1, 1, 1};
int dy[] = {-1, 0, 1, -1, 1, -1, 0, 1};

// Game board
char board[HEIGHT][WIDTH];

// Initialize the game board
void init_board() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            board[i][j] = (rand() % 2) ? ALIVE : DEAD;
        }
    }
}

// Get the number of living neighbors for a cell
int get_num_neighbors(int x, int y) {
    int num_neighbors = 0;
    for (int i = 0; i < 8; i++) {
        int nx = x + dx[i];
        int ny = y + dy[i];

        // Wrap around the edges of the board
        if (nx < 0) nx = WIDTH - 1;
        else if (nx >= WIDTH) nx = 0;
        if (ny < 0) ny = HEIGHT - 1;
        else if (ny >= HEIGHT) ny = 0;

        if (board[ny][nx] == ALIVE) num_neighbors++;
    }

    return num_neighbors;
}

// Update the game board to the next generation
void update_board() {
    // Create a temporary board to store the new generation
    char new_board[HEIGHT][WIDTH];

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int num_neighbors = get_num_neighbors(i, j);

            // Apply the rules of the Game of Life
            if (board[i][j] == ALIVE) {
                if (num_neighbors < 2 || num_neighbors > 3) {
                    new_board[i][j] = DEAD; // Overcrowding or isolation
                } else {
                    new_board[i][j] = ALIVE; // Survival
                }
            } else {
                if (num_neighbors == 3) {
                    new_board[i][j] = ALIVE; // Reproduction
                } else {
                    new_board[i][j] = DEAD; // Stillbirth
                }
            }
        }
    }

    // Copy the new generation to the original board
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            board[i][j] = new_board[i][j];
        }
    }
}

// Print the game board
void print_board() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", board[i][j]);
        }
        printf("\n");
    }
}

int main() {
    // Initialize the game board
    init_board();

    // Run the game loop
    while (1) {
        // Update the game board to the next generation
        update_board();

        // Print the game board
        print_board();

        // Sleep for a bit to slow down the game
        usleep(100000);
    }

    return 0;
}