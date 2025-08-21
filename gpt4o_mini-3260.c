//GPT-4o-mini DATASET v1.0 Category: Terminal Based Game ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 5
#define TREASURES 5
#define TRAPS 3
#define EMPTY '.'
#define TREASURE 'T'
#define TRAP 'X'
#define PLAYER 'P'

typedef struct {
    int x;
    int y;
} Position;

char grid[GRID_SIZE][GRID_SIZE];
Position player;

void initialize_grid() {
    // Fill the grid with EMPTY spaces
    for (int i = 0; i < GRID_SIZE; i++)
        for (int j = 0; j < GRID_SIZE; j++)
            grid[i][j] = EMPTY;

    // Place treasures
    for (int i = 0; i < TREASURES; i++) {
        int x, y;
        do {
            x = rand() % GRID_SIZE;
            y = rand() % GRID_SIZE;
        } while (grid[x][y] != EMPTY);
        grid[x][y] = TREASURE;
    }

    // Place traps
    for (int i = 0; i < TRAPS; i++) {
        int x, y;
        do {
            x = rand() % GRID_SIZE;
            y = rand() % GRID_SIZE;
        } while (grid[x][y] != EMPTY);
        grid[x][y] = TRAP;
    }

    // Place player in the starting position
    player.x = 0;
    player.y = 0;
    grid[player.x][player.y] = PLAYER;
}

void display_grid() {
    printf("\nCurrent Grid:\n");
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++)
            printf("%c ", grid[i][j]);
        printf("\n");
    }
}

void move_player(char direction) {
    int new_x = player.x;
    int new_y = player.y;
    switch (direction) {
        case 'w': new_x--; break; // Move Up
        case 's': new_x++; break; // Move Down
        case 'a': new_y--; break; // Move Left
        case 'd': new_y++; break; // Move Right
        default: return;
    }

    // Check for boundaries
    if (new_x >= 0 && new_x < GRID_SIZE && new_y >= 0 && new_y < GRID_SIZE) {
        // Check for treasures and traps
        if (grid[new_x][new_y] == TREASURE) {
            printf("You found a treasure!\n");
        } else if (grid[new_x][new_y] == TRAP) {
            printf("You stepped on a trap! Game Over!\n");
            exit(0);
        }

        // Update the grid and player's position
        grid[player.x][player.y] = EMPTY; // Leave the current position empty
        player.x = new_x;
        player.y = new_y;
        grid[player.x][player.y] = PLAYER;
    } else {
        printf("You can't walk outside the grid!\n");
    }
}

int main() {
    srand(time(NULL)); // Seed random number generator
    initialize_grid();

    char move;
    while (1) {
        display_grid();
        printf("Move (w/a/s/d), or q to quit: ");
        move = getchar();
        while (getchar() != '\n'); // Clear buffer
        
        if (move == 'q') {
            printf("Thanks for playing!\n");
            break;
        }
        
        move_player(move);
    }

    return 0;
}