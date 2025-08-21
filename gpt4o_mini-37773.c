//GPT-4o-mini DATASET v1.0 Category: Tic Tac Toe AI ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <stdbool.h>

#define SIZE 3

char board[SIZE][SIZE];
bool gameOver = false;
pthread_mutex_t lock;

void initializeBoard() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = ' ';
        }
    }
}

void printBoard() {
    printf("\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%c", board[i][j]);
            if (j < SIZE - 1) printf("|");
        }
        printf("\n");
        if (i < SIZE - 1) {
            printf("-----\n");
        }
    }
    printf("\n");
}

bool checkWin(char player) {
    for (int i = 0; i < SIZE; i++) {
        if (board[i][0] == player && board[i][1] == player && board[i][2] == player) return true;
        if (board[0][i] == player && board[1][i] == player && board[2][i] == player) return true;
    }
    if (board[0][0] == player && board[1][1] == player && board[2][2] == player) return true;
    if (board[0][2] == player && board[1][1] == player && board[2][0] == player) return true;
    return false;
}

bool isFull() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == ' ') return false;
        }
    }
    return true;
}

void* playerTurn(void* arg) {
    int row, col;
    while (!gameOver) {
        printf("Enter your move (row and column): ");
        scanf("%d %d", &row, &col);
        pthread_mutex_lock(&lock);
        if (row >= 0 && row < SIZE && col >= 0 && col < SIZE && board[row][col] == ' ') {
            board[row][col] = 'X';
            printBoard();
            if (checkWin('X')) {
                printf("You win!\n");
                gameOver = true;
            } else if (isFull()) {
                printf("It's a draw!\n");
                gameOver = true;
            }
        } else {
            printf("Invalid move, try again.\n");
        }
        pthread_mutex_unlock(&lock);
        sleep(1); // Make it more interactive
    }
    return NULL;
}

void* aiTurn(void* arg) {
    while (!gameOver) {
        pthread_mutex_lock(&lock);
        if (isFull()) {
            pthread_mutex_unlock(&lock);
            break;
        }
        
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (board[i][j] == ' ') {
                    board[i][j] = 'O';
                    printBoard();
                    if (checkWin('O')) {
                        printf("AI wins!\n");
                        gameOver = true;
                    } else if (isFull()) {
                        printf("It's a draw!\n");
                        gameOver = true;
                    }
                    pthread_mutex_unlock(&lock);
                    return NULL;
                }
            }
        }
        pthread_mutex_unlock(&lock);
        sleep(1); // Make it more interactive
    }
    return NULL;
}

int main() {
    pthread_mutex_init(&lock, NULL);
    pthread_t playerThread, aiThread;

    initializeBoard();
    printBoard();

    pthread_create(&playerThread, NULL, playerTurn, NULL);
    pthread_create(&aiThread, NULL, aiTurn, NULL);

    pthread_join(playerThread, NULL);
    pthread_join(aiThread, NULL);

    pthread_mutex_destroy(&lock);
    return 0;
}