//Falcon-180B DATASET v1.0 Category: Memory Game ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define SIZE 10
#define NUM_THREADS 5

int board[SIZE][SIZE];
int num_matches = 0;
int num_moves = 0;
int total_moves = 0;

void init_board() {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            board[i][j] = -1;
        }
    }
}

void *thread_func(void *arg) {
    int i, j;
    int start_row = (int) arg;
    for (i = start_row; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            if (board[i][j] == -1) {
                board[i][j] = (int) pthread_self();
                num_moves++;
                if (check_match()) {
                    num_matches++;
                    total_moves = num_moves;
                }
            }
        }
    }
    pthread_exit(0);
}

int check_match() {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            if (board[i][j] == -1) {
                return 0;
            }
        }
    }
    return 1;
}

int main() {
    srand(time(NULL));
    init_board();
    pthread_t threads[NUM_THREADS];
    int i;
    for (i = 0; i < NUM_THREADS; i++) {
        int start_row = rand() % SIZE;
        pthread_create(&threads[i], NULL, thread_func, (void *) start_row);
    }
    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }
    printf("Total moves: %d\n", total_moves);
    printf("Matches found: %d\n", num_matches);
    return 0;
}