//GPT-4o-mini DATASET v1.0 Category: Table Game ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 5
#define MAX_TREASURES 3
#define MAX_TRAPS 3

typedef struct {
    int x;
    int y;
} Position;

void initializeBoard(char board[SIZE][SIZE], Position treasures[MAX_TREASURES], Position traps[MAX_TRAPS]) {
    // Initialize the board with empty spaces
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = '.';
        }
    }

    // Place treasures randomly
    for (int i = 0; i < MAX_TREASURES; i++) {
        int x, y;
        do {
            x = rand() % SIZE;
            y = rand() % SIZE;
        } while (board[x][y] != '.');
        board[x][y] = 'T';  // Mark treasure
        treasures[i] = (Position){x, y};
    }

    // Place traps randomly
    for (int i = 0; i < MAX_TRAPS; i++) {
        int x, y;
        do {
            x = rand() % SIZE;
            y = rand() % SIZE;
        } while (board[x][y] != '.');
        board[x][y] = 'X';  // Mark trap
        traps[i] = (Position){x, y};
    }
}

void displayBoard(char board[SIZE][SIZE]) {
    printf("\n=== Game Board ===\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
    printf("===================\n");
}

int main() {
    srand(time(NULL));
    char board[SIZE][SIZE];
    Position treasures[MAX_TREASURES];
    Position traps[MAX_TRAPS];

    initializeBoard(board, treasures, traps);

    int playerCount;
    printf("Welcome to the Treasure Hunt Table Game!\n");
    printf("How many players are there? (1-4): ");
    scanf("%d", &playerCount);
    if (playerCount < 1 || playerCount > 4) {
        printf("Invalid player count! Please restart the game.\n");
        return 1;
    }

    int playerPositions[4][2] = {{0, 0}, {0, 1}, {0, 2}, {0, 3}};
    for (int i = 0; i < playerCount; i++) {
        board[playerPositions[i][0]][playerPositions[i][1]] = 'P';
    }

    int currentPlayer = 0;
    int treasuresFound = 0;

    while (treasuresFound < MAX_TREASURES) {
        displayBoard(board);
        printf("Player %d's turn!\n", currentPlayer + 1);
        
        int move;
        printf("Choose your move (1: Up, 2: Down, 3: Left, 4: Right): ");
        scanf("%d", &move);

        // Calculate the new position based on player input
        int newX = playerPositions[currentPlayer][0];
        int newY = playerPositions[currentPlayer][1];

        switch (move) {
            case 1: newX--; break;  // Move Up
            case 2: newX++; break;  // Move Down
            case 3: newY--; break;  // Move Left
            case 4: newY++; break;  // Move Right
            default:
                printf("Invalid move! Try again.\n");
                continue;
        }

        // Check for boundaries
        if (newX < 0 || newX >= SIZE || newY < 0 || newY >= SIZE) {
            printf("Move out of bounds! Try again.\n");
            continue;
        }

        // Update player position
        board[playerPositions[currentPlayer][0]][playerPositions[currentPlayer][1]] = '.';
        playerPositions[currentPlayer][0] = newX;
        playerPositions[currentPlayer][1] = newY;

        // Check for treasures or traps
        char cell = board[newX][newY];
        if (cell == 'T') {
            printf("Congratulations! Player %d found a treasure!\n", currentPlayer + 1);
            treasuresFound++;
            board[newX][newY] = '.';  // Remove treasure from board
        } else if (cell == 'X') {
            printf("Oh no! Player %d fell into a trap!\n", currentPlayer + 1);
            break; // Game over for that player
        }

        // Move to the next player
        currentPlayer = (currentPlayer + 1) % playerCount;
    }

    printf("Game Over! Total Treasures Found: %d\n", treasuresFound);
    return 0;
}