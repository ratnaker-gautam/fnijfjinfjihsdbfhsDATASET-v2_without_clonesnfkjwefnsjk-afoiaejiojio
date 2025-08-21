//GPT-4o-mini DATASET v1.0 Category: Checkers Game ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>

#define BOARD_SIZE 8
#define EMPTY ' '
#define PLAYER1 'X'
#define PLAYER2 'O'

char board[BOARD_SIZE][BOARD_SIZE];
int turn; // 0 for player1, 1 for player2
pthread_mutex_t lock;

void initialize_board() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if ((i + j) % 2 == 1 && i < 3)
                board[i][j] = PLAYER1;
            else if ((i + j) % 2 == 1 && i > 4)
                board[i][j] = PLAYER2;
            else
                board[i][j] = EMPTY;
        }
    }
}

void print_board() {
    printf("\n  A B C D E F G H\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", i + 1);
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

int is_valid_move(char player, int from_row, int from_col, int to_row, int to_col) {
    if (to_row < 0 || to_row >= BOARD_SIZE || to_col < 0 || to_col >= BOARD_SIZE)
        return 0;

    if (board[to_row][to_col] != EMPTY)
        return 0;

    if (player == PLAYER1) {
        if (from_row - to_row == 1 && abs(from_col - to_col) == 1)
            return 1; // Normal move
    } else {
        if (to_row - from_row == 1 && abs(from_col - to_col) == 1)
            return 1; // Normal move
    }

    return 0;
}

void* player_move(void* arg) {
    int player_id = *(int*)arg;
    char player = (player_id == 0) ? PLAYER1 : PLAYER2;

    while (1) {
        pthread_mutex_lock(&lock);

        if (turn != player_id) {
            pthread_mutex_unlock(&lock);
            usleep(100000); // Wait for a bit and retry
            continue;
        }

        print_board();
        printf("Player %d (%c), enter your move (e.g., A3 B4): ", player_id + 1, player);
        
        char from_col_char, to_col_char;
        int from_row, to_row;
        scanf(" %c%d %c%d", &from_col_char, &from_row, &to_col_char, &to_row);

        int from_col = from_col_char - 'A';
        int to_col = to_col_char - 'A';
        from_row -= 1;
        to_row -= 1;

        if (is_valid_move(player, from_row, from_col, to_row, to_col)) {
            board[to_row][to_col] = player;
            board[from_row][from_col] = EMPTY;
            turn = 1 - player_id; // Switch turn
        } else {
            printf("Invalid move! Please try again.\n");
        }

        pthread_mutex_unlock(&lock);
    }
    return NULL;
}

int main() {
    initialize_board();
    turn = 0;
    pthread_mutex_init(&lock, NULL);

    pthread_t player1_thread, player2_thread;
    int player1_id = 0, player2_id = 1;

    pthread_create(&player1_thread, NULL, player_move, (void*)&player1_id);
    pthread_create(&player2_thread, NULL, player_move, (void*)&player2_id);

    pthread_join(player1_thread, NULL);
    pthread_join(player2_thread, NULL);

    pthread_mutex_destroy(&lock);
    return 0;
}