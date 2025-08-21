//Falcon2-11B DATASET v1.0 Category: Game of Life ; Style: multi-threaded
#include <stdio.h>
#include <pthread.h>
#include <stdbool.h>

#define CELL_WIDTH 10
#define CELL_HEIGHT 10
#define CELL_COUNT (CELL_WIDTH * CELL_HEIGHT)
#define NEIGHBORS 4

// Define the board state as a 2D array of boolean values
bool board[CELL_COUNT];

// Function to initialize the board with random initial state
void initBoard() {
    for (int i = 0; i < CELL_COUNT; i++) {
        board[i] = rand() % 2 == 0;
    }
}

// Function to calculate the state of a cell based on its neighbors
bool calculateNeighbors(int x, int y) {
    int neighbors = 0;

    // Calculate the number of live neighbors for the current cell
    for (int dx = -NEIGHBORS; dx <= NEIGHBORS; dx++) {
        for (int dy = -NEIGHBORS; dy <= NEIGHBORS; dy++) {
            if (x + dx >= 0 && x + dx < CELL_WIDTH &&
                y + dy >= 0 && y + dy < CELL_HEIGHT &&
                board[x + dx + y * CELL_WIDTH]) {
                neighbors++;
            }
        }
    }

    // Check if the cell is dead or alive based on its neighbors
    return board[x + y * CELL_WIDTH] && neighbors == 2 ||
           board[x + y * CELL_WIDTH] && neighbors == 3 ||
          !board[x + y * CELL_WIDTH] && neighbors == 3;
}

// Function to update the board state based on the current generation
void updateBoard() {
    for (int i = 0; i < CELL_COUNT; i++) {
        board[i] = calculateNeighbors(i % CELL_WIDTH, i / CELL_WIDTH);
    }
}

// Function to print the current board state
void printBoard() {
    for (int i = 0; i < CELL_COUNT; i++) {
        if (board[i]) {
            printf("X ");
        } else {
            printf("  ");
        }
    }
    printf("\n");
}

// Function to run the game of life for a specified number of generations
void runGameOfLife(int numGenerations) {
    for (int i = 0; i < numGenerations; i++) {
        updateBoard();
        printBoard();
    }
}

int main() {
    pthread_t thread1, thread2;

    // Initialize the board with random initial state
    initBoard();

    // Run the game of life for 5 generations in separate threads
    pthread_create(&thread1, NULL, runGameOfLife, (void*)5);
    pthread_create(&thread2, NULL, runGameOfLife, (void*)5);

    // Wait for both threads to finish
    pthread_join(thread1, NULL);
    pthread_join(thread2, NULL);

    // Print the final board state
    printf("Final board state:\n");
    printBoard();

    return 0;
}