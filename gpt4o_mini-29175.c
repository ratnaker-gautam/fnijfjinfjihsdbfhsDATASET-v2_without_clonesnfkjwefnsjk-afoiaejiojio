//GPT-4o-mini DATASET v1.0 Category: Table Game ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 5
#define TREASURES 3
#define TRAPS 2

typedef enum { EMPTY, TREASURE, TRAP } Cell;

typedef struct {
    int x;
    int y;
    int score;
} Player;

void initializeBoard(Cell board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            board[i][j] = EMPTY;

    // Place treasures
    for (int i = 0; i < TREASURES; i++) {
        int x, y;
        do {
            x = rand() % SIZE;
            y = rand() % SIZE;
        } while (board[x][y] != EMPTY);
        board[x][y] = TREASURE;
    }

    // Place traps
    for (int i = 0; i < TRAPS; i++) {
        int x, y;
        do {
            x = rand() % SIZE;
            y = rand() % SIZE;
        } while (board[x][y] != EMPTY);
        board[x][y] = TRAP;
    }
}

void printBoard(Cell board[SIZE][SIZE], Player players[2]) {
    printf("   ");
    for (int i = 0; i < SIZE; i++)
        printf("%2d ", i);
    printf("\n");

    for (int i = 0; i < SIZE; i++) {
        printf("%2d ", i);
        for (int j = 0; j < SIZE; j++) {
            int found = 0;
            for (int k = 0; k < 2; k++) {
                if (players[k].x == i && players[k].y == j) {
                    printf(" P%d", k + 1);
                    found = 1;
                    break;
                }
            }
            if (!found) {
                if (board[i][j] == EMPTY) {
                    printf(" . ");
                } else if (board[i][j] == TREASURE) {
                    printf(" T ");
                } else if (board[i][j] == TRAP) {
                    printf(" X ");
                }
            }
        }
        printf("\n");
    }

    printf("Scores: P1=%d, P2=%d\n", players[0].score, players[1].score);
}

int isValidMove(int x, int y) {
    return x >= 0 && x < SIZE && y >= 0 && y < SIZE;
}

void movePlayer(Cell board[SIZE][SIZE], Player* player) {
    int dx, dy;
    printf("Player at (%d, %d), enter move (dx dy): ", player->x, player->y);
    scanf("%d %d", &dx, &dy);

    int newX = player->x + dx;
    int newY = player->y + dy;

    if (isValidMove(newX, newY)) {
        player->x = newX;
        player->y = newY;

        if (board[newX][newY] == TREASURE) {
            player->score++;
            board[newX][newY] = EMPTY; // Remove the treasure
            printf("Player found a treasure!\n");
        } else if (board[newX][newY] == TRAP) {
            player->score--;
            board[newX][newY] = EMPTY; // Remove the trap
            printf("Player landed on a trap!\n");
        } else {
            printf("Player moved to empty space.\n");
        }
    } else {
        printf("Invalid move. Try again.\n");
    }
}

int main() {
    srand(time(NULL));
    Cell board[SIZE][SIZE];
    Player players[2] = {{0, 0, 0}, {SIZE - 1, SIZE - 1, 0}}; // Starting positions

    initializeBoard(board);

    while (1) {
        printBoard(board, players);
        for (int i = 0; i < 2; i++) {
            movePlayer(board, &players[i]);
        }

        // Check for winning condition (e.g., first player to score 5)
        if (players[0].score >= 5) {
            printf("Player 1 wins!\n");
            return 0;
        } else if (players[1].score >= 5) {
            printf("Player 2 wins!\n");
            return 0;
        }
    }

    return 0;
}