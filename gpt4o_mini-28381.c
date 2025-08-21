//GPT-4o-mini DATASET v1.0 Category: Tic Tac Toe AI ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define SIZE 3
#define EMPTY ' '
#define PLAYER 'X'
#define AI 'O'

char board[SIZE][SIZE];
pthread_mutex_t mutex;

void initialize_board() {
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            board[i][j] = EMPTY;
}

void print_board() {
    printf("\nCurrent Board:\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

int check_winner() {
    // Check rows and columns
    for (int i = 0; i < SIZE; i++) {
        if (board[i][0] != EMPTY && board[i][0] == board[i][1] && board[i][1] == board[i][2])
            return board[i][0];
        if (board[0][i] != EMPTY && board[0][i] == board[1][i] && board[2][i] == board[0][i])
            return board[0][i];
    }
    // Check diagonals
    if (board[0][0] != EMPTY && board[0][0] == board[1][1] && board[1][1] == board[2][2])
        return board[0][0];
    if (board[0][2] != EMPTY && board[0][2] == board[1][1] && board[1][1] == board[2][0])
        return board[0][2];

    return EMPTY; // No winner yet
}

int is_board_full() {
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            if (board[i][j] == EMPTY)
                return 0; // Not full
    return 1; // Full
}

void* ai_turn(void* arg) {
    pthread_mutex_lock(&mutex);
    
    int row, col;
    do {
        row = rand() % SIZE;
        col = rand() % SIZE;
    } while (board[row][col] != EMPTY);
    board[row][col] = AI;

    printf("AI placed '%c' at (%d, %d)\n", AI, row, col);
    pthread_mutex_unlock(&mutex);
    
    return NULL;
}

void* player_turn(void* arg) {
    int row, col;
    printf("Enter your move as 'row col': ");
    scanf("%d %d", &row, &col);
    
    pthread_mutex_lock(&mutex);
    
    if (row >= 0 && row < SIZE && col >= 0 && col < SIZE && board[row][col] == EMPTY) {
        board[row][col] = PLAYER;
        printf("Player placed '%c' at (%d, %d)\n", PLAYER, row, col);
    } else {
        printf("Invalid move. Try again.\n");
    }
    
    pthread_mutex_unlock(&mutex);
    
    return NULL;
}

int main() {
    srand(time(NULL));
    pthread_mutex_init(&mutex, NULL);
    
    initialize_board();
    
    while (1) {
        print_board();
        
        pthread_t player_thread, ai_thread;
        pthread_create(&player_thread, NULL, player_turn, NULL);
        pthread_join(player_thread, NULL);
        
        if (check_winner() == PLAYER) {
            print_board();
            printf("Player wins!\n");
            break;
        }
        if (is_board_full()) {
            print_board();
            printf("It's a draw!\n");
            break;
        }
        
        pthread_create(&ai_thread, NULL, ai_turn, NULL);
        pthread_join(ai_thread, NULL);
        
        if (check_winner() == AI) {
            print_board();
            printf("AI wins!\n");
            break;
        }
        if (is_board_full()) {
            print_board();
            printf("It's a draw!\n");
            break;
        }
    }
    
    pthread_mutex_destroy(&mutex);
    return 0;
}