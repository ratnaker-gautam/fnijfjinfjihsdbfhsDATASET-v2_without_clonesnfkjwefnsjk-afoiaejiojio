//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define WIDTH 80
#define HEIGHT 25

// Game of Life board
int board[HEIGHT][WIDTH];

// Thread data structure
typedef struct thread_data_t {
    int start_row;
    int end_row;
} thread_data_t;

// Function to calculate the next generation of the board
void *calculate_next_generation(void *arg) {
    thread_data_t *data = (thread_data_t *)arg;

    // Iterate over the rows assigned to this thread
    for (int i = data->start_row; i < data->end_row; i++) {
        for (int j = 0; j < WIDTH; j++) {
            // Count the number of alive neighbors
            int neighbors = 0;
            for (int k = -1; k <= 1; k++) {
                for (int l = -1; l <= 1; l++) {
                    if (i + k >= 0 && i + k < HEIGHT && j + l >= 0 && j + l < WIDTH &&
                        !(k == 0 && l == 0) && board[i + k][j + l]) {
                        neighbors++;
                    }
                }
            }

            // Apply the rules of the Game of Life
            if (board[i][j]) {
                if (neighbors == 2 || neighbors == 3) {
                    board[i][j] = 1;
                } else {
                    board[i][j] = 0;
                }
            } else {
                if (neighbors == 3) {
                    board[i][j] = 1;
                }
            }
        }
    }

    return NULL;
}

// Main function
int main() {
    // Initialize the board
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            board[i][j] = rand() % 2;
        }
    }

    // Create a thread pool
    pthread_t threads[4];
    thread_data_t data[4];

    // Divide the board into four equal parts and assign each part to a thread
    for (int i = 0; i < 4; i++) {
        data[i].start_row = i * HEIGHT / 4;
        data[i].end_row = (i + 1) * HEIGHT / 4;
        pthread_create(&threads[i], NULL, calculate_next_generation, &data[i]);
    }

    // Wait for all threads to finish
    for (int i = 0; i < 4; i++) {
        pthread_join(threads[i], NULL);
    }

    // Print the new board
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", board[i][j] ? '#' : ' ');
        }
        printf("\n");
    }

    return 0;
}