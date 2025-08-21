//GPT-4o-mini DATASET v1.0 Category: Terminal Based Game ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 5
#define TREASURE 'T'
#define MONSTER 'M'
#define PLAYER_SYMBOL 'P'
#define EMPTY ' '
#define MAX_TREASURE 3
#define MAX_MONSTERS 2

typedef struct {
    int x, y, treasures;
} Player;

void initializeGrid(char grid[GRID_SIZE][GRID_SIZE], Player *player) {
    for (int i = 0; i < GRID_SIZE; i++)
        for (int j = 0; j < GRID_SIZE; j++)
            grid[i][j] = EMPTY;

    // Place the player at the top-left corner
    player->x = 0;
    player->y = 0;
    player->treasures = 0;
    grid[player->x][player->y] = PLAYER_SYMBOL;

    // Place treasures randomly
    for (int i = 0; i < MAX_TREASURE; i++) {
        int x = rand() % GRID_SIZE;
        int y = rand() % GRID_SIZE;

        // Ensure treasure doesn't spawn on player or existing treasure
        while ((x == player->x && y == player->y) || grid[x][y] == TREASURE) {
            x = rand() % GRID_SIZE;
            y = rand() % GRID_SIZE;
        }
        grid[x][y] = TREASURE;
    }

    // Place monsters randomly
    for (int i = 0; i < MAX_MONSTERS; i++) {
        int x = rand() % GRID_SIZE;
        int y = rand() % GRID_SIZE;

        // Ensure monster doesn't spawn on player or existing monster
        while ((x == player->x && y == player->y) || grid[x][y] == MONSTER || grid[x][y] == TREASURE) {
            x = rand() % GRID_SIZE;
            y = rand() % GRID_SIZE;
        }
        grid[x][y] = MONSTER;
    }
}

void printGrid(char grid[GRID_SIZE][GRID_SIZE]) {
    printf("\n");
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++)
            printf("%c ", grid[i][j]);
        printf("\n");
    }
    printf("\n");
}

void movePlayer(char grid[GRID_SIZE][GRID_SIZE], Player *player, int dx, int dy) {
    int newX = player->x + dx;
    int newY = player->y + dy;

    if (newX >= 0 && newX < GRID_SIZE && newY >= 0 && newY < GRID_SIZE) {
        grid[player->x][player->y] = EMPTY; // Clear old position

        if (grid[newX][newY] == TREASURE) {
            player->treasures++;
            printf("You found a treasure! Total treasures: %d\n", player->treasures);
        } else if (grid[newX][newY] == MONSTER) {
            printf("A monster attacks you! Game Over!\n");
            exit(0);
        }
        
        player->x = newX;
        player->y = newY;
        grid[player->x][player->y] = PLAYER_SYMBOL; // Update new position
    } else {
        printf("You can't move outside the grid!\n");
    }
}

int main() {
    char grid[GRID_SIZE][GRID_SIZE];
    Player player;
    char move;
    
    srand(time(NULL));
    initializeGrid(grid, &player);

    while (1) {
        printGrid(grid);
        printf("Move (w/a/s/d): ");
        scanf(" %c", &move);

        switch (move) {
            case 'w': movePlayer(grid, &player, -1, 0); break; // Up
            case 'a': movePlayer(grid, &player, 0, -1); break; // Left
            case 's': movePlayer(grid, &player, 1, 0); break; // Down
            case 'd': movePlayer(grid, &player, 0, 1); break; // Right
            default: printf("Invalid move! Use w/a/s/d.\n"); break;
        }
    }

    return 0;
}