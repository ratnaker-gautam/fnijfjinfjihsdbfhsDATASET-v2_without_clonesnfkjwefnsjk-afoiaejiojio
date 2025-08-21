//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>

// Board dimensions
#define WIDTH 80
#define HEIGHT 24

// Number of threads
#define NUM_THREADS 4

// Cell states
#define DEAD 0
#define ALIVE 1

// Board data structure
typedef struct {
    int cells[HEIGHT][WIDTH];
    sem_t lock;
} board_t;

// Function to initialize the board
void init_board(board_t *board) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            board->cells[i][j] = rand() % 2;
        }
    }
}

// Function to print the board
void print_board(board_t *board) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", board->cells[i][j] ? 'O' : ' ');
        }
        printf("\n");
    }
}

// Function to count the number of living neighbors of a cell
int count_neighbors(board_t *board, int i, int j) {
    int count = 0;
    for (int ii = -1; ii <= 1; ii++) {
        for (int jj = -1; jj <= 1; jj++) {
            if (ii == 0 && jj == 0) {
                continue;
            }
            int ii_wrapped = (i + ii + HEIGHT) % HEIGHT;
            int jj_wrapped = (j + jj + WIDTH) % WIDTH;
            count += board->cells[ii_wrapped][jj_wrapped];
        }
    }
    return count;
}

// Function to update the state of a cell
void update_cell(board_t *board, int i, int j) {
    int num_neighbors = count_neighbors(board, i, j);
    if (board->cells[i][j] == ALIVE) {
        if (num_neighbors < 2 || num_neighbors > 3) {
            board->cells[i][j] = DEAD;
        }
    } else {
        if (num_neighbors == 3) {
            board->cells[i][j] = ALIVE;
        }
    }
}

// Thread function
void *thread_main(void *arg) {
    board_t *board = (board_t *)arg;

    while (1) {
        sem_wait(&board->lock);
        // Update the board
        for (int i = 0; i < HEIGHT; i++) {
            for (int j = 0; j < WIDTH; j++) {
                update_cell(board, i, j);
            }
        }
        sem_post(&board->lock);
    }

    return NULL;
}

int main() {
    // Initialize the board
    board_t board;
    sem_init(&board.lock, 0, 1);
    init_board(&board);

    // Create the threads
    pthread_t threads[NUM_THREADS];
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_main, &board);
    }

    // Join the threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Destroy the semaphore
    sem_destroy(&board.lock);

    // Print the final board
    print_board(&board);

    return 0;
}