//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define SIZE 8

char board[SIZE][SIZE];

void initialize_board() {
    // Initialize the chess board
    char initial[SIZE][SIZE] = {
        {'r', 'n', 'b', 'q', 'k', 'b', 'n', 'r'},
        {'p', 'p', 'p', 'p', 'p', 'p', 'p', 'p'},
        {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
        {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
        {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
        {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
        {'P', 'P', 'P', 'P', 'P', 'P', 'P', 'P'},
        {'R', 'N', 'B', 'Q', 'K', 'B', 'N', 'R'}
    };
    
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = initial[i][j];
        }
    }
}

void print_board() {
    printf("\n  a b c d e f g h\n");
    printf(" +----------------+\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d|", SIZE - i);
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("|\n");
    }
    printf(" +----------------+\n");
}

int is_valid_move(int from_row, int from_col, int to_row, int to_col) {
    // Simplified move validation
    if (to_row < 0 || to_row >= SIZE || to_col < 0 || to_col >= SIZE) return 0;
    if (board[from_row][from_col] == ' ' || 
        (board[to_row][to_col] != ' ' && 
        ((board[from_row][from_col] < 'a' && board[to_row][to_col] < 'a') || 
        (board[from_row][from_col] > 'Z' && board[to_row][to_col] > 'Z')))) {
        return 0;
    }
    return 1;
}

void *ai_move(void *arg) {
    // Simple AI logic to make a random move
    // Note: For demonstration, this simply moves a pawn forward.
    sleep(2);
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == 'P' && is_valid_move(i, j, i + 1, j)) {
                board[i + 1][j] = board[i][j];
                board[i][j] = ' ';
                printf("AI moved: P from (%d, %d) to (%d, %d)\n", i, j, i + 1, j);
                return NULL;
            }
        }
    }
    return NULL;
}

void *player_move(void *arg) {
    char move[5];
    while (1) {
        printf("Enter your move (e.g., 'e2 e4'): ");
        fgets(move, sizeof(move), stdin);
        
        int from_row = SIZE - (move[1] - '0');
        int from_col = move[0] - 'a';
        int to_row = SIZE - (move[4] - '0');
        int to_col = move[3] - 'a';

        if (is_valid_move(from_row, from_col, to_row, to_col)) {
            board[to_row][to_col] = board[from_row][from_col];
            board[from_row][from_col] = ' ';
            print_board();
            return NULL;
        } else {
            printf("Invalid move. Please try again.\n");
        }
    }
}

int main() {
    pthread_t player_thread, ai_thread;
    initialize_board();
    print_board();

    while (1) {
        pthread_create(&player_thread, NULL, player_move, NULL);
        pthread_join(player_thread, NULL);

        pthread_create(&ai_thread, NULL, ai_move, NULL);
        pthread_join(ai_thread, NULL);
    }

    return 0;
}