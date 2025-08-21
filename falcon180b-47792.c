//Falcon-180B DATASET v1.0 Category: Matrix operations ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 10
#define MAX_PLAYERS 4

int main(int argc, char *argv[]) {
    int num_players = argc - 1;
    if (num_players < 2 || num_players > MAX_PLAYERS) {
        printf("Error: Please run with 2-4 players.\n");
        return 1;
    }

    srand(time(NULL));
    int players[MAX_PLAYERS];
    for (int i = 0; i < num_players; i++) {
        int id = rand() % MAX_PLAYERS;
        while (players[id]!= 0) {
            id = rand() % MAX_PLAYERS;
        }
        players[id] = i + 1;
    }

    printf("Player IDs:\n");
    for (int i = 0; i < num_players; i++) {
        printf("%d: %d\n", i + 1, players[i]);
    }

    int board[ROWS][COLS];
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j] = rand() % 10;
        }
    }

    printf("\nInitial board:\n");
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }

    int turn = 0;
    while (turn < num_players * ROWS) {
        int player = players[turn % num_players];
        printf("\nPlayer %d's turn:\n", player);
        int choice;
        scanf("%d", &choice);

        int row = choice / COLS;
        int col = choice % COLS;

        if (row < 0 || row >= ROWS || col < 0 || col >= COLS) {
            printf("Invalid choice.\n");
            turn++;
            continue;
        }

        if (board[row][col]!= 0) {
            printf("Cell already chosen.\n");
            turn++;
            continue;
        }

        board[row][col] = player;
        printf("Cell (%d,%d) chosen by player %d.\n", row, col, player);

        int sum = 0;
        for (int i = 0; i < ROWS; i++) {
            for (int j = 0; j < COLS; j++) {
                sum += board[i][j];
            }
        }

        if (sum == 0) {
            printf("Game over! Player %d wins.\n", player);
            break;
        }

        turn++;
    }

    return 0;
}