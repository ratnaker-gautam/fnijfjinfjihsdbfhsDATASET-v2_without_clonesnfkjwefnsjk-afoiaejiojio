//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define SIZE 10
#define NUM_THREADS 4
#define MAX_TIME 10

// Global variables
int board[SIZE][SIZE];
int time_left;
int num_moves;
int num_threads;
int player;
int board_size;
int *row;
int *col;

// Function prototypes
void init_board();
void print_board();
int check_win();
void *thread_func(void *param);

int main() {
    srand(time(NULL));
    init_board();
    printf("Starting game with %d threads\n", NUM_THREADS);

    pthread_t threads[NUM_THREADS];
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_func, (void *)i);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    print_board();
    return 0;
}

void init_board() {
    board_size = SIZE;
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = 0;
        }
    }
}

void print_board() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

int check_win() {
    int count = 0;
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == player) {
                count++;
            }
        }
    }
    if (count == SIZE) {
        return 1;
    }
    return 0;
}

void *thread_func(void *param) {
    int id = (int)param;
    int row = rand() % SIZE;
    int col = rand() % SIZE;
    while (board[row][col]!= 0) {
        row = rand() % SIZE;
        col = rand() % SIZE;
    }
    board[row][col] = player;
    num_moves++;
    if (check_win()) {
        printf("Player %d wins!\n", player);
        exit(0);
    }
    pthread_exit(NULL);
}