//GPT-4o-mini DATASET v1.0 Category: Table Game ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 5
#define TREASURE 'T'
#define MONSTER 'M'
#define EMPTY ' '
#define PLAYER 'P'
#define MAX_TREASURES 5
#define MAX_MONSTERS 3

typedef struct {
    int row;
    int col;
} Position;

void initializeGrid(char grid[GRID_SIZE][GRID_SIZE], Position* player, Position treasures[], Position monsters[]);
void displayGrid(char grid[GRID_SIZE][GRID_SIZE], Position player);
int movePlayer(char grid[GRID_SIZE][GRID_SIZE], Position* player, char direction);
void placeItem(char grid[GRID_SIZE][GRID_SIZE], char item, Position pos);
int isPositionAvailable(char grid[GRID_SIZE][GRID_SIZE], Position pos);
int checkGameStatus(char grid[GRID_SIZE][GRID_SIZE], Position player);

int main() {
    char grid[GRID_SIZE][GRID_SIZE];
    Position player;
    Position treasures[MAX_TREASURES];
    Position monsters[MAX_MONSTERS];
    int treasuresCollected = 0;
    int gameOver = 0;
    char move;

    srand(time(NULL));
    initializeGrid(grid, &player, treasures, monsters);

    while (!gameOver) {
        displayGrid(grid, player);
        printf("Move (W/A/S/D): ");
        scanf(" %c", &move);
        move = toupper(move);
        
        if (movePlayer(grid, &player, move) == 0) {
            gameOver = checkGameStatus(grid, player);
            if (grid[player.row][player.col] == TREASURE) {
                treasuresCollected++;
                printf("You collected a treasure! Total treasures: %d\n", treasuresCollected);
                grid[player.row][player.col] = EMPTY; // Remove the treasure after collection
            }
        } else {
            printf("Invalid move! Try again.\n");
        }
        
        if (treasuresCollected == MAX_TREASURES) {
            printf("Congratulations! You collected all treasures!\n");
            gameOver = 1;
        }
    }

    printf("Game Over!\n");
    return 0;
}

void initializeGrid(char grid[GRID_SIZE][GRID_SIZE], Position* player, Position treasures[], Position monsters[]) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = EMPTY;
        }
    }
    
    player->row = rand() % GRID_SIZE;
    player->col = rand() % GRID_SIZE;
    grid[player->row][player->col] = PLAYER;

    for (int i = 0; i < MAX_TREASURES; i++) {
        do {
            treasures[i].row = rand() % GRID_SIZE;
            treasures[i].col = rand() % GRID_SIZE;
        } while (!isPositionAvailable(grid, treasures[i]));
        placeItem(grid, TREASURE, treasures[i]);
    }

    for (int i = 0; i < MAX_MONSTERS; i++) {
        do {
            monsters[i].row = rand() % GRID_SIZE;
            monsters[i].col = rand() % GRID_SIZE;
        } while (!isPositionAvailable(grid, monsters[i]));
        placeItem(grid, MONSTER, monsters[i]);
    }
}

void displayGrid(char grid[GRID_SIZE][GRID_SIZE], Position player) {
    printf("\nGrid Layout:\n");
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (i == player.row && j == player.col)
                printf("%c ", PLAYER);
            else
                printf("%c ", grid[i][j]);
        }
        printf("\n");
    }
}

int movePlayer(char grid[GRID_SIZE][GRID_SIZE], Position* player, char direction) {
    Position newPos = *player;

    switch (direction) {
        case 'W': newPos.row--; break; // Up
        case 'S': newPos.row++; break; // Down
        case 'A': newPos.col--; break; // Left
        case 'D': newPos.col++; break; // Right
        default: return -1; // Invalid move
    }

    if (newPos.row >= 0 && newPos.row < GRID_SIZE && newPos.col >= 0 && newPos.col < GRID_SIZE) {
        *player = newPos;
        return 0; // Move successful
    }
    
    return -1; // Move failed
}

void placeItem(char grid[GRID_SIZE][GRID_SIZE], char item, Position pos) {
    grid[pos.row][pos.col] = item;
}

int isPositionAvailable(char grid[GRID_SIZE][GRID_SIZE], Position pos) {
    return (grid[pos.row][pos.col] == EMPTY);
}

int checkGameStatus(char grid[GRID_SIZE][GRID_SIZE], Position player) {
    return (grid[player.row][player.col] == MONSTER);
}