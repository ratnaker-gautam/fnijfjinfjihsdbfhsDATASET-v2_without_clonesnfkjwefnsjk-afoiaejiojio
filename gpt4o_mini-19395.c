//GPT-4o-mini DATASET v1.0 Category: Table Game ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PLAYERS 4
#define MAX_TURNS 5
#define TABLE_SIZE 10

// Function Prototypes
void initializeBoard(char board[TABLE_SIZE][TABLE_SIZE]);
void printBoard(char board[TABLE_SIZE][TABLE_SIZE]);
void placePlayers(char board[TABLE_SIZE][TABLE_SIZE], char players[MAX_PLAYERS]);
void playGame(char board[TABLE_SIZE][TABLE_SIZE], char players[MAX_PLAYERS]);

int main() {
    char board[TABLE_SIZE][TABLE_SIZE];
    char players[MAX_PLAYERS] = {'A', 'B', 'C', 'D'};

    initializeBoard(board);
    placePlayers(board, players);
    printBoard(board);
    playGame(board, players);

    return 0;
}

void initializeBoard(char board[TABLE_SIZE][TABLE_SIZE]) {
    for (int i = 0; i < TABLE_SIZE; i++) {
        for (int j = 0; j < TABLE_SIZE; j++) {
            board[i][j] = '.';
        }
    }
}

void printBoard(char board[TABLE_SIZE][TABLE_SIZE]) {
    printf("Current Board:\n");
    for (int i = 0; i < TABLE_SIZE; i++) {
        for (int j = 0; j < TABLE_SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

void placePlayers(char board[TABLE_SIZE][TABLE_SIZE], char players[MAX_PLAYERS]) {
    srand(time(NULL));
    for (int i = 0; i < MAX_PLAYERS; i++) {
        int posX = rand() % TABLE_SIZE;
        int posY = rand() % TABLE_SIZE;
        // Avoid placing players on the same spot
        while (board[posX][posY] != '.') {
            posX = rand() % TABLE_SIZE;
            posY = rand() % TABLE_SIZE;
        }
        board[posX][posY] = players[i];
    }
}

void playGame(char board[TABLE_SIZE][TABLE_SIZE], char players[MAX_PLAYERS]) {
    for (int turn = 0; turn < MAX_TURNS; turn++) {
        printf("Turn %d\n", turn + 1);
        for (int i = 0; i < MAX_PLAYERS; i++) {
            int posX, posY;
            printf("Player %c, enter your new position (row col): ", players[i]);
            scanf("%d %d", &posX, &posY);

            // Validate input
            if (posX < 0 || posX >= TABLE_SIZE || posY < 0 || posY >= TABLE_SIZE) {
                printf("Invalid position! Try again.\n");
                i--; // repeat this player's turn
                continue;
            }

            // Move player
            for (int j = 0; j < MAX_PLAYERS; j++) {
                if (players[j] != players[i] && board[posX][posY] == players[j]) {
                    printf("Player %c was knocked out by player %c!\n", players[j], players[i]);
                    board[posX][posY] = players[i]; // Take the position
                    break;
                }
            }
            board[posX][posY] = players[i];
            printBoard(board);
        }
    }
}