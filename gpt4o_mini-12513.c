//GPT-4o-mini DATASET v1.0 Category: Checkers Game ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <stdbool.h>
#include <unistd.h>

#define BOARD_SIZE 8
#define EMPTY ' '
#define PLAYER1 'X'
#define PLAYER2 'O'

char board[BOARD_SIZE][BOARD_SIZE];
bool game_over = false;
pthread_mutex_t lock;

void initialize_board() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if ((i + j) % 2 != 0) {
                if (i < 3) board[i][j] = PLAYER1; // Player 1 pieces
                else if (i > 4) board[i][j] = PLAYER2; // Player 2 pieces
                else board[i][j] = EMPTY; // Empty spaces
            } else {
                board[i][j] = EMPTY; // Empty spaces on even-indexed squares
            }
        }
    }
}

void print_board() {
    pthread_mutex_lock(&lock);
    printf("\n  0 1 2 3 4 5 6 7\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", i);
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
    pthread_mutex_unlock(&lock);
}

bool is_valid_move(int start_x, int start_y, int end_x, int end_y, char player) {
    if (end_x < 0 || end_x >= BOARD_SIZE || end_y < 0 || end_y >= BOARD_SIZE) return false;
    if (board[end_x][end_y] != EMPTY) return false;
    
    int direction = (player == PLAYER1) ? 1 : -1;
    if (end_x == start_x + direction && abs(end_y - start_y) == 1) return true; // Normal move
    if (end_x == start_x + direction * 2 && abs(end_y - start_y) == 2) { // Capture move
        int mid_x = (start_x + end_x) / 2;
        int mid_y = (start_y + end_y) / 2;
        if (board[mid_x][mid_y] != EMPTY && board[mid_x][mid_y] != player) return true;
    }
    return false;
}

void* player_turn(void* arg) {
    char player = *(char*)arg;
    
    while (!game_over) {
        int start_x, start_y, end_x, end_y;
        print_board();
        printf("Player %c's turn. Enter your move (start_x start_y end_x end_y): ", player);
        scanf("%d %d %d %d", &start_x, &start_y, &end_x, &end_y);
        
        if (is_valid_move(start_x, start_y, end_x, end_y, player)) {
            pthread_mutex_lock(&lock);
            board[end_x][end_y] = player;
            board[start_x][start_y] = EMPTY; // Move the piece
            // Handle capture
            if (abs(end_x - start_x) == 2) {
                int mid_x = (start_x + end_x) / 2;
                int mid_y = (start_y + end_y) / 2;
                board[mid_x][mid_y] = EMPTY; // Remove the captured piece
            }
            pthread_mutex_unlock(&lock);
        } else {
            printf("Invalid move. Try again.\n");
        }
        
        // Check if game over
        // (Implement simple condition for checking game over)
        // In a real case, you would check if a player has pieces remaining
        game_over = false; // Placeholder
    }
    return NULL;
}

int main() {
    pthread_t player1_thread, player2_thread;
    char player1 = PLAYER1;
    char player2 = PLAYER2;

    pthread_mutex_init(&lock, NULL);
    initialize_board();
    
    pthread_create(&player1_thread, NULL, player_turn, (void*)&player1);
    pthread_create(&player2_thread, NULL, player_turn, (void*)&player2);
    
    pthread_join(player1_thread, NULL);
    pthread_join(player2_thread, NULL);
    
    printf("Game Over!\n");
    print_board();
    
    pthread_mutex_destroy(&lock);
    return 0;
}