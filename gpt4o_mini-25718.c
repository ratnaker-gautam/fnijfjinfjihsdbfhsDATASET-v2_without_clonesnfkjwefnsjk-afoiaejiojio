//GPT-4o-mini DATASET v1.0 Category: Memory Game ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 4
#define TOTAL_PAIRS (GRID_SIZE * GRID_SIZE / 2)

char symbols[] = {'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H'};
char grid[GRID_SIZE][GRID_SIZE];
char revealed[GRID_SIZE][GRID_SIZE] = {{0}};

// Function prototypes
void initializeGrid();
void shuffleSymbols();
void printGrid();
int checkMatch(int x1, int y1, int x2, int y2);
int isGameWon();
void makeMove();
void playGame();

int main() {
    srand(time(NULL)); // Seed the random number generator
    playGame();
    return 0;
}

// Initialize the grid with pairs of symbols
void initializeGrid() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = ' ';
        }
    }
    shuffleSymbols();
}

// Shuffle symbols randomly in the grid
void shuffleSymbols() {
    int indices[GRID_SIZE * GRID_SIZE];
    
    for (int i = 0; i < TOTAL_PAIRS; i++) {
        indices[i * 2] = i;
        indices[i * 2 + 1] = i;
    }
    
    for (int i = 0; i < GRID_SIZE * GRID_SIZE; i++) {
        int rnd = rand() % (GRID_SIZE * GRID_SIZE);
        int temp = indices[i];
        indices[i] = indices[rnd];
        indices[rnd] = temp;
    }
    
    for (int i = 0; i < GRID_SIZE * GRID_SIZE; i++) {
        grid[i / GRID_SIZE][i % GRID_SIZE] = symbols[indices[i]];
    }
}

// Print the current grid status
void printGrid() {
    printf("Current Grid:\n");
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (revealed[i][j]) {
                printf("%c ", grid[i][j]);
            } else {
                printf("_ ");
            }
        }
        printf("\n");
    }
    printf("\n");
}

// Check if two selected positions match
int checkMatch(int x1, int y1, int x2, int y2) {
    if (grid[x1][y1] == grid[x2][y2]) {
        revealed[x1][y1] = 1;
        revealed[x2][y2] = 1;
        printf("Match found! %c\n", grid[x1][y1]);
        return 1;
    } else {
        printf("No match. %c and %c\n", grid[x1][y1], grid[x2][y2]);
        return 0;
    }
}

// Check if the game is won (all symbols matched)
int isGameWon() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (!revealed[i][j]) {
                return 0; // There are still hidden symbols
            }
        }
    }
    return 1; // All symbols revealed
}

// Handle the player's move
void makeMove() {
    int x1, y1, x2, y2;
    printf("Enter the coordinates of the first card (row col): ");
    scanf("%d %d", &x1, &y1);
    printf("Enter the coordinates of the second card (row col): ");
    scanf("%d %d", &x2, &y2);
    
    if (x1 < 0 || x1 >= GRID_SIZE || y1 < 0 || y1 >= GRID_SIZE ||
        x2 < 0 || x2 >= GRID_SIZE || y2 < 0 || y2 >= GRID_SIZE ||
        (x1 == x2 && y1 == y2) ||
        revealed[x1][y1] || revealed[x2][y2]) {
        printf("Invalid move, try again.\n");
    } else {
        revealed[x1][y1] = 1;
        revealed[x2][y2] = 1;
        printGrid();
        
        if (!checkMatch(x1, y1, x2, y2)) {
            revealed[x1][y1] = 0;
            revealed[x2][y2] = 0;
        }
    }
}

// Main game loop
void playGame() {
    initializeGrid();
    
    while (!isGameWon()) {
        printGrid();
        makeMove();
    }
    
    printf("Congratulations! You've matched all the symbols.\n");
}