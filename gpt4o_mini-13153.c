//GPT-4o-mini DATASET v1.0 Category: Checkers Game ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <string.h>

#define BOARD_SIZE 8
#define EMPTY ' '
#define PLAYER1 'X'
#define PLAYER2 'O'

char board[BOARD_SIZE][BOARD_SIZE];
pthread_mutex_t mutex;

void initialize_board() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (i < 3 && (i + j) % 2 == 1) {
                board[i][j] = PLAYER1;
            } else if (i > 4 && (i + j) % 2 == 1) {
                board[i][j] = PLAYER2;
            } else {
                board[i][j] = EMPTY;
            }
        }
    }
}

void print_board() {
    printf("\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

int is_valid_move(int fromX, int fromY, int toX, int toY, char player) {
    if (toX < 0 || toX >= BOARD_SIZE || toY < 0 || toY >= BOARD_SIZE)
        return 0;
    if (board[toX][toY] != EMPTY)
        return 0;
    int direction = (player == PLAYER1) ? 1 : -1;
    if (toX - fromX == direction && abs(toY - fromY) == 1)
        return 1; // ordinary move
    if (toX - fromX == 2 * direction && abs(toY - fromY) == 2) {
        int middleX = (fromX + toX) / 2;
        int middleY = (fromY + toY) / 2;
        if (board[middleX][middleY] != EMPTY && board[middleX][middleY] != player)
            return 1; // jump move
    }
    return 0;
}

void move_piece(int fromX, int fromY, int toX, int toY) {
    char player = board[fromX][fromY];
    board[fromX][fromY] = EMPTY;
    board[toX][toY] = player;

    // Check if it was a jump move
    if (abs(toX - fromX) == 2) {
        int middleX = (fromX + toX) / 2;
        int middleY = (fromY + toY) / 2;
        board[middleX][middleY] = EMPTY; // Remove the jumped piece
    }
}

void* player_turn(void* arg) {
    char player = *(char*)arg;
    int fromX, fromY, toX, toY;

    while (1) {
        pthread_mutex_lock(&mutex);
        print_board();
        printf("Player %c, enter your move (fromX fromY toX toY): ", player);
        scanf("%d %d %d %d", &fromX, &fromY, &toX, &toY);

        if (is_valid_move(fromX, fromY, toX, toY, player)) {
            move_piece(fromX, fromY, toX, toY);
            pthread_mutex_unlock(&mutex);
            break;
        } else {
            printf("Invalid move. Try again.\n");
            pthread_mutex_unlock(&mutex);
        }
    }
    return NULL;
}

int main() {
    pthread_t players[2];
    char player_symbols[2] = { PLAYER1, PLAYER2 };

    // Initialize the game
    initialize_board();
    pthread_mutex_init(&mutex, NULL);

    // Create threads for each player
    pthread_create(&players[0], NULL, player_turn, (void*)&player_symbols[0]);
    pthread_create(&players[1], NULL, player_turn, (void*)&player_symbols[1]);

    // Join threads after they have finished
    pthread_join(players[0], NULL);
    pthread_join(players[1], NULL);

    print_board();
    printf("Game Over!\n");

    pthread_mutex_destroy(&mutex);
    return 0;
}