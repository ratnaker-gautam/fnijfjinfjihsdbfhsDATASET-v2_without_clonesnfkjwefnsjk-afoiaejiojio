//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <string.h>

#define WIDTH 20
#define HEIGHT 20
#define GENERATIONS 100
#define DELAY 100000 // Microseconds

char board[HEIGHT][WIDTH];
char next_board[HEIGHT][WIDTH];
pthread_mutex_t board_mutex;

void init_board() {
    srand(time(NULL));
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            board[i][j] = rand() % 2; // Randomly populate the board with live or dead cells
        }
    }
}

void print_board() {
    system("clear"); // Clear the console for rendering
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            printf(board[i][j] ? "██" : "  "); // Print alive cells as block and dead cells as space
        }
        printf("\n");
    }
}

int count_neighbors(int x, int y) {
    int count = 0;
    for (int dx = -1; dx <= 1; ++dx) {
        for (int dy = -1; dy <= 1; ++dy) {
            if (dx == 0 && dy == 0) continue; // Skip the cell itself
            int nx = x + dx, ny = y + dy;
            if (nx >= 0 && nx < HEIGHT && ny >= 0 && ny < WIDTH) {
                count += board[nx][ny]; // Count alive neighbors
            }
        }
    }
    return count;
}

void* update_board(void* arg) {
    while (1) {
        pthread_mutex_lock(&board_mutex);
        for (int i = 0; i < HEIGHT; ++i) {
            for (int j = 0; j < WIDTH; ++j) {
                int neighbors = count_neighbors(i, j);
                if (board[i][j]) {
                    next_board[i][j] = (neighbors == 2 || neighbors == 3) ? 1 : 0; // Live cell rules
                } else {
                    next_board[i][j] = (neighbors == 3) ? 1 : 0; // Dead cell rule
                }
            }
        }
        memcpy(board, next_board, sizeof(board)); // Copy next state to current state
        pthread_mutex_unlock(&board_mutex);
        usleep(DELAY); // Delay for next generation
    }
    return NULL;
}

void* render_board(void* arg) {
    while (1) {
        pthread_mutex_lock(&board_mutex);
        print_board(); // Render the board
        pthread_mutex_unlock(&board_mutex);
        usleep(DELAY); // Delay before next render
    }
    return NULL;
}

int main() {
    init_board();
    pthread_mutex_init(&board_mutex, NULL);
    
    pthread_t update_thread, render_thread;
    pthread_create(&update_thread, NULL, update_board, NULL);
    pthread_create(&render_thread, NULL, render_board, NULL);
    
    pthread_join(update_thread, NULL);
    pthread_join(render_thread, NULL);

    pthread_mutex_destroy(&board_mutex);
    return 0;
}