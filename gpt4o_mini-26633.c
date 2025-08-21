//GPT-4o-mini DATASET v1.0 Category: Table Game ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 5
#define TREASURE 'T'
#define TRAP 'X'
#define EMPTY '.'
#define PLAYER1 '1'
#define PLAYER2 '2'

void initializeGrid(char grid[SIZE][SIZE], int treasureCount, int trapCount);
void displayGrid(char grid[SIZE][SIZE]);
int makeMove(char grid[SIZE][SIZE], int *playerScore, int playerNumber, int x, int y);
int isValidMove(int x, int y);
void getPlayerMove(int playerNumber, int *x, int *y);
void playGame();

int main() {
    playGame();
    return 0;
}

void playGame() {
    char grid[SIZE][SIZE];
    int player1Score = 0, player2Score = 0;
    int turn = 1; // Player 1 starts first
    int rounds = 10; // Total rounds of the game

    // Initialize game grid with treasures and traps
    initializeGrid(grid, 5, 5);

    for (int i = 0; i < rounds; i++) {
        displayGrid(grid);
        
        printf("Player %d's turn:\n", turn);
        int x, y;
        getPlayerMove(turn, &x, &y);

        // Execute the move and adjust scores
        if (makeMove(grid, (turn == 1) ? &player1Score : &player2Score, turn, x, y)) {
            printf("Player %d collected a treasure!\n", turn);
        } else {
            printf("Player %d hit a trap!\n", turn);
        }

        // Switch turns
        turn = (turn == 1) ? 2 : 1;
    }

    // Final scores
    printf("Final Scores:\n");
    printf("Player 1: %d\n", player1Score);
    printf("Player 2: %d\n", player2Score);
    if (player1Score > player2Score) {
        printf("Player 1 wins!\n");
    } else if (player2Score > player1Score) {
        printf("Player 2 wins!\n");
    } else {
        printf("It's a draw!\n");
    }
}

void initializeGrid(char grid[SIZE][SIZE], int treasureCount, int trapCount) {
    // Set all cells to empty
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            grid[i][j] = EMPTY;

    // Place treasures randomly on the grid
    srand(time(NULL));
    for (int i = 0; i < treasureCount; i++) {
        int x, y;
        do {
            x = rand() % SIZE;
            y = rand() % SIZE;
        } while (grid[x][y] != EMPTY);
        grid[x][y] = TREASURE;
    }

    // Place traps randomly on the grid
    for (int i = 0; i < trapCount; i++) {
        int x, y;
        do {
            x = rand() % SIZE;
            y = rand() % SIZE;
        } while (grid[x][y] != EMPTY);
        grid[x][y] = TRAP;
    }
}

void displayGrid(char grid[SIZE][SIZE]) {
    printf("Current grid status:\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", grid[i][j]);
        }
        printf("\n");
    }
}

int makeMove(char grid[SIZE][SIZE], int *playerScore, int playerNumber, int x, int y) {
    if (isValidMove(x, y)) {
        if (grid[x][y] == TREASURE) {
            (*playerScore)++;
            grid[x][y] = EMPTY; // Collect the treasure
            return 1; // Treasure collected
        } else if (grid[x][y] == TRAP) {
            grid[x][y] = EMPTY; // Hit a trap but still move
            return 0; // Hit a trap
        }
    } else {
        printf("Invalid move! Please try again.\n");
    }
    return -1; // Invalid move, do nothing
}

int isValidMove(int x, int y) {
    return (x >= 0 && x < SIZE && y >= 0 && y < SIZE);
}

void getPlayerMove(int playerNumber, int *x, int *y) {
    printf("Enter the coordinates (row and column) for Player %d (0-%d): ", playerNumber, SIZE-1);
    scanf("%d %d", x, y);
}