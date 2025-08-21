//GEMINI-pro DATASET v1.0 Category: Temperature monitor ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define N_PLAYERS 4
#define BOARD_SIZE 10
#define MAX_TEMP 100

typedef struct {
    int x;
    int y;
    int temperature;
} Player;

Player players[N_PLAYERS];
int board[BOARD_SIZE][BOARD_SIZE];

void init_board() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board[i][j] = rand() % MAX_TEMP;
        }
    }
}

void init_players() {
    for (int i = 0; i < N_PLAYERS; i++) {
        players[i].x = rand() % BOARD_SIZE;
        players[i].y = rand() % BOARD_SIZE;
        players[i].temperature = board[players[i].x][players[i].y];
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

void print_players() {
    for (int i = 0; i < N_PLAYERS; i++) {
        printf("Player %d: (%d, %d), temperature: %d\n", i + 1, players[i].x, players[i].y, players[i].temperature);
    }
}

void move_players() {
    for (int i = 0; i < N_PLAYERS; i++) {
        int dx = rand() % 3 - 1;
        int dy = rand() % 3 - 1;
        if (players[i].x + dx >= 0 && players[i].x + dx < BOARD_SIZE && players[i].y + dy >= 0 && players[i].y + dy < BOARD_SIZE) {
            players[i].x += dx;
            players[i].y += dy;
            players[i].temperature = board[players[i].x][players[i].y];
        }
    }
}

void check_temperatures() {
    for (int i = 0; i < N_PLAYERS; i++) {
        if (players[i].temperature >= MAX_TEMP / 2) {
            printf("Player %d is too hot!\n", i + 1);
        } else if (players[i].temperature <= MAX_TEMP / 4) {
            printf("Player %d is too cold!\n", i + 1);
        }
    }
}

int main() {
    srand(time(NULL));

    init_board();
    init_players();

    while (1) {
        print_board();
        print_players();
        move_players();
        check_temperatures();
        sleep(1);
    }

    return 0;
}