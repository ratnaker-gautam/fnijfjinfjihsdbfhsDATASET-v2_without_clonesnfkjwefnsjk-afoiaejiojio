//Falcon-180B DATASET v1.0 Category: Terminal Based Game ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define MAX_PLAYERS 10
#define BOARD_SIZE 10

int board[BOARD_SIZE][BOARD_SIZE];
int player_count = 0;
int game_over = 0;

void init_board() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board[i][j] = 0;
        }
    }
}

void print_board() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

void* player_thread(void* arg) {
    int id = *(int*) arg;
    char c;

    while (1) {
        printf("Player %d's turn: ", id);
        scanf(" %c", &c);

        int x = (int) (c - '0');
        int y = (int) (rand() % BOARD_SIZE);

        if (board[y][x] == 0) {
            board[y][x] = id + 1;
            break;
        }
    }

    pthread_exit(0);
}

int main() {
    srand(time(NULL));
    init_board();

    int players[MAX_PLAYERS];
    int num_players = 0;

    while (num_players < 2 || num_players > MAX_PLAYERS) {
        printf("Enter number of players (2-10): ");
        scanf("%d", &num_players);
    }

    for (int i = 0; i < num_players; i++) {
        players[i] = i + 1;
    }

    for (int i = 0; i < num_players; i++) {
        pthread_t thread_id;
        pthread_create(&thread_id, NULL, player_thread, &players[i]);
    }

    for (int i = 0; i < num_players; i++) {
        pthread_join(NULL, NULL);
    }

    print_board();

    game_over = 1;

    return 0;
}