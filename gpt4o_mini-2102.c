//GPT-4o-mini DATASET v1.0 Category: Tic Tac Toe AI ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <stdbool.h>

#define SIZE 3

char board[SIZE][SIZE];
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
bool game_over = false;

void initialize_board() {
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            board[i][j] = ' ';
}

void print_board() {
    printf("\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf(" %c ", board[i][j]);
            if (j < SIZE - 1)
                printf("|");
        }
        printf("\n");
        if (i < SIZE - 1)
            printf("---|---|---\n");
    }
    printf("\n");
}

bool is_winner(char player) {
    for (int i = 0; i < SIZE; i++) {
        // Check rows and columns
        if ((board[i][0] == player && board[i][1] == player && board[i][2] == player) ||
            (board[0][i] == player && board[1][i] == player && board[2][i] == player))
            return true;
    }
    // Check diagonals
    if ((board[0][0] == player && board[1][1] == player && board[2][2] == player) ||
        (board[2][0] == player && board[1][1] == player && board[0][2] == player))
        return true;
    
    return false;
}

bool is_board_full() {
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            if (board[i][j] == ' ')
                return false;
    return true;
}

void *player_move(void *arg) {
    int row, col;
    while (!game_over) {
        printf("Enter your move (row and column): ");
        scanf("%d %d", &row, &col);
        pthread_mutex_lock(&mutex);
        if (row >= 0 && row < SIZE && col >= 0 && col < SIZE && board[row][col] == ' ') {
            board[row][col] = 'X';
            print_board();
            if (is_winner('X')) {
                printf("Player wins!\n");
                game_over = true;
            }
        } else {
            printf("Invalid move. Try again.\n");
        }
        pthread_mutex_unlock(&mutex);
    }
    return NULL;
}

void *ai_move(void *arg) {
    while (!game_over) {
        sleep(1);  // Give some delay for AI to think
        pthread_mutex_lock(&mutex);
        if (!game_over) {
            for (int i = 0; i < SIZE; i++) {
                for (int j = 0; j < SIZE; j++) {
                    if (board[i][j] == ' ') {
                        board[i][j] = 'O';
                        print_board();
                        if (is_winner('O')) {
                            printf("AI wins!\n");
                            game_over = true;
                        }
                        break;
                    }
                    if (game_over) break;
                }
                if (game_over) break;
            }
        }
        if (!game_over && is_board_full()) {
            printf("It's a draw!\n");
            game_over = true;
        }
        pthread_mutex_unlock(&mutex);
    }
    return NULL;
}

int main() {
    initialize_board();
    print_board();
    
    pthread_t player_thread, ai_thread;
    pthread_create(&player_thread, NULL, player_move, NULL);
    pthread_create(&ai_thread, NULL, ai_move, NULL);
    
    pthread_join(player_thread, NULL);
    pthread_join(ai_thread, NULL);
    
    return 0;
}