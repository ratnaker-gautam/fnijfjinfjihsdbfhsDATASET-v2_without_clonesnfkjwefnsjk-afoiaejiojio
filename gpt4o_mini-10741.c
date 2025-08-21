//GPT-4o-mini DATASET v1.0 Category: Table Game ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 5
#define TREASURE 'T'
#define TRAP 'X'
#define EMPTY '.'

// Function prototypes
void initializeBoard(char board[SIZE][SIZE]);
void printBoard(char board[SIZE][SIZE]);
void placeTreasures(char board[SIZE][SIZE], int numTreasures);
void placeTraps(char board[SIZE][SIZE], int numTraps);
int movePlayer(int* playerX, int* playerY, char direction, char board[SIZE][SIZE]);
void playGame();

int main() {
    playGame();
    return 0;
}

void initializeBoard(char board[SIZE][SIZE]) {
    for(int i = 0; i < SIZE; i++)
        for(int j = 0; j < SIZE; j++)
            board[i][j] = EMPTY;
}

void printBoard(char board[SIZE][SIZE]) {
    for(int i = 0; i < SIZE; i++) {
        for(int j = 0; j < SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

void placeTreasures(char board[SIZE][SIZE], int numTreasures) {
    srand(time(NULL));
    for(int i = 0; i < numTreasures; i++) {
        int x, y;
        do {
            x = rand() % SIZE;
            y = rand() % SIZE;
        } while(board[x][y] != EMPTY);
        board[x][y] = TREASURE;
    }
}

void placeTraps(char board[SIZE][SIZE], int numTraps) {
    srand(time(NULL) + 1); // Different seed for traps
    for(int i = 0; i < numTraps; i++) {
        int x, y;
        do {
            x = rand() % SIZE;
            y = rand() % SIZE;
        } while(board[x][y] != EMPTY);
        board[x][y] = TRAP;
    }
}

int movePlayer(int* playerX, int* playerY, char direction, char board[SIZE][SIZE]) {
    int newX = *playerX;
    int newY = *playerY;

    switch(direction) {
        case 'w': // Up
            newX--;
            break;
        case 's': // Down
            newX++;
            break;
        case 'a': // Left
            newY--;
            break;
        case 'd': // Right
            newY++;
            break;
        default:
            printf("Invalid move. Please use w, a, s, d keys!\n");
            return 0;
    }

    if(newX >= 0 && newX < SIZE && newY >= 0 && newY < SIZE) {
        *playerX = newX;
        *playerY = newY;
        if(board[newX][newY] == TREASURE) {
            printf("You've found a treasure!\n");
            board[newX][newY] = EMPTY; // Remove treasure after finding it
            return 1; // Treasure found
        } else if(board[newX][newY] == TRAP) {
            printf("Oh no! You've fallen into a trap!\n");
            return -1; // Trap hit
        }
        return 0; // No treasure or trap
    } else {
        printf("You can't move outside the board!\n");
        return 0;
    }
}

void playGame() {
    char board[SIZE][SIZE];
    int player1X = 0, player1Y = 0;
    int player2X = SIZE - 1, player2Y = SIZE - 1;
    int player1Score = 0, player2Score = 0;

    initializeBoard(board);
    placeTreasures(board, 3);
    placeTraps(board, 3);

    while(player1Score < 3 && player2Score < 3) {
        printf("\nCurrent Board:\n");
        printBoard(board);
        
        // Player 1's turn
        printf("Player 1 - Enter move (w/a/s/d): ");
        char move1;
        scanf(" %c", &move1);
        int result1 = movePlayer(&player1X, &player1Y, move1, board);
        if(result1 == 1) player1Score++;
        if(result1 == -1) break; // Player 1 hit a trap

        // Player 2's turn
        printf("\nCurrent Board:\n");
        printBoard(board);
        printf("Player 2 - Enter move (w/a/s/d): ");
        char move2;
        scanf(" %c", &move2);
        int result2 = movePlayer(&player2X, &player2Y, move2, board);
        if(result2 == 1) player2Score++;
        if(result2 == -1) break; // Player 2 hit a trap
    }

    printf("\nGame Over! Scores:\nPlayer 1: %d\nPlayer 2: %d\n", player1Score, player2Score);
}