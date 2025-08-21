//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define SIZE 10
#define NUM_PLAYERS 2
#define NUM_THREADS 2

int board[SIZE][SIZE];
int players[NUM_PLAYERS];
int winner = -1;

void drawBoard() {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            if (board[i][j] == 1) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int checkWinner() {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            if (board[i][j] == 0) {
                return 0;
            }
        }
    }
    return 1;
}

void* playerThread(void* arg) {
    int playerId = *((int*) arg);
    int i, j;
    while (winner == -1) {
        for (i = 0; i < SIZE; i++) {
            for (j = 0; j < SIZE; j++) {
                if (board[i][j] == 0) {
                    if (playerId == 0) {
                        board[i][j] = 1;
                    } else {
                        board[i][j] = 2;
                    }
                    winner = playerId;
                }
            }
        }
        usleep(100000);
    }
}

int main() {
    int i, j;
    srand(time(0));
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            board[i][j] = rand() % 2;
        }
    }
    drawBoard();
    pthread_t threads[NUM_THREADS];
    int threadArgs[NUM_THREADS];
    for (i = 0; i < NUM_THREADS; i++) {
        threadArgs[i] = i;
        pthread_create(&threads[i], NULL, playerThread, &threadArgs[i]);
    }
    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }
    if (winner == 0) {
        printf("Player 1 wins!\n");
    } else {
        printf("Player 2 wins!\n");
    }
    return 0;
}