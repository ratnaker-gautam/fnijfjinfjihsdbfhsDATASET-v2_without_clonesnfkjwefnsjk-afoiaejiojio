//GPT-4o-mini DATASET v1.0 Category: Terminal Based Game ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 5
#define TREASURE 'T'
#define TRAP 'X'
#define EMPTY ' '
#define PLAYER 'P'

typedef struct {
    int x;
    int y;
} Player;

void initializeGrid(char grid[GRID_SIZE][GRID_SIZE], int treasureCount, int trapCount);
void printGrid(char grid[GRID_SIZE][GRID_SIZE], Player player);
int movePlayer(Player *player, char direction, char grid[GRID_SIZE][GRID_SIZE]);
void placeItem(char grid[GRID_SIZE][GRID_SIZE], char item);
void gameOver();

int main() {
    srand(time(NULL));
    
    char grid[GRID_SIZE][GRID_SIZE];
    Player player = {0, 0};  // Start player at the top-left corner
    int treasuresFound = 0;
    int trapsTriggered = 0;

    initializeGrid(grid, 3, 2);  // Place 3 treasures and 2 traps

    while (1) {
        printGrid(grid, player);
        printf("Treasures Found: %d\tTraps Triggered: %d\n", treasuresFound, trapsTriggered);
        printf("Move (w/a/s/d) or quit (q): ");
        
        char move;
        scanf(" %c", &move);
        
        if (move == 'q') {
            printf("Thanks for playing!\n");
            break;
        }

        int result = movePlayer(&player, move, grid);
        if (result == 1) {
            treasuresFound++;
            printf("Treasure found!\n");
        } else if (result == -1) {
            trapsTriggered++;
            printf("Trap triggered! Game Over!\n");
            gameOver();
            break;
        }
    }

    return 0;
}

void initializeGrid(char grid[GRID_SIZE][GRID_SIZE], int treasureCount, int trapCount) {
    // Fill the grid with empty spaces
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = EMPTY;
        }
    }

    // Place treasures and traps
    for (int i = 0; i < treasureCount; i++) {
        placeItem(grid, TREASURE);
    }
    for (int i = 0; i < trapCount; i++) {
        placeItem(grid, TRAP);
    }
}

void printGrid(char grid[GRID_SIZE][GRID_SIZE], Player player) {
    printf("\nGrid:\n");
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (i == player.x && j == player.y) {
                printf(" %c ", PLAYER);
            } else {
                printf(" %c ", grid[i][j]);
            }
        }
        printf("\n");
    }
}

int movePlayer(Player *player, char direction, char grid[GRID_SIZE][GRID_SIZE]) {
    int newX = player->x;
    int newY = player->y;

    switch (direction) {
        case 'w': newX--; break;
        case 's': newX++; break;
        case 'a': newY--; break;
        case 'd': newY++; break;
        default: return 0;  // No valid movement
    }

    // Check for grid bounds
    if (newX < 0 || newX >= GRID_SIZE || newY < 0 || newY >= GRID_SIZE) {
        printf("Invalid move! You hit the wall.\n");
        return 0;
    }

    // Check the current cell
    char currentCell = grid[newX][newY];
    if (currentCell == TREASURE) {
        grid[newX][newY] = EMPTY;  // Remove the treasure
        player->x = newX;
        player->y = newY;
        return 1;  // Treasure found
    } else if (currentCell == TRAP) {
        return -1;  // Trap triggered
    }

    // Move player to the new position
    player->x = newX;
    player->y = newY;
    return 0;  // Just moved to an empty space
}

void placeItem(char grid[GRID_SIZE][GRID_SIZE], char item) {
    int x, y;
    do {
        x = rand() % GRID_SIZE;
        y = rand() % GRID_SIZE;
    } while (grid[x][y] != EMPTY);  // Ensure no overlap
    grid[x][y] = item;
}

void gameOver() {
    printf("Game Over! Better luck next time.\n");
    exit(0);
}