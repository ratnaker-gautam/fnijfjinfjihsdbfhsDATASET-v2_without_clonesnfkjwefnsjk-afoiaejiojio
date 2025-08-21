//GEMINI-pro DATASET v1.0 Category: Space Invaders Game Clone ; Style: scalable
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

typedef struct {
    int x, y;
} point_t;

typedef struct {
    int lives;
    point_t pos;
    int dir;
} player_t;

typedef struct {
    point_t pos;
    int dir;
} alien_t;

#define ROWS 10
#define COLS 10
typedef alien_t grid_t[ROWS][COLS];

int main() {
    srand(time(NULL));  // Random seed

    player_t player = {3, ROWS - 1, 0};
    grid_t grid;
    int i, j, alive = 1;

    // Initialize grid
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            grid[i][j].pos.x = j;
            grid[i][j].pos.y = i;
            grid[i][j].dir = rand() % 2 ? 1 : -1;
        }
    }

    // Main game loop
    while (alive) {
        system("clear");  // Clear terminal

        // Draw grid
        for (i = 0; i < ROWS; i++) {
            for (j = 0; j < COLS; j++) {
                if (grid[i][j].pos.x == player.pos.x && grid[i][j].pos.y == player.pos.y) {
                    printf("P");  // Player
                } else if (grid[i][j].pos.y > 0) {
                    printf("A");  // Alien
                } else {
                    printf(".");  // Empty space
                }
            }
            printf("\n");
        }

        // Move aliens
        for (i = 0; i < ROWS; i++) {
            for (j = 0; j < COLS; j++) {
                if (grid[i][j].pos.y > 0) {
                    grid[i][j].pos.x += grid[i][j].dir;
                    if (grid[i][j].pos.x < 0 || grid[i][j].pos.x >= COLS) {
                        grid[i][j].dir *= -1;
                        grid[i][j].pos.y--;
                    }
                }
            }
        }

        // Check for collisions
        for (i = 0; i < ROWS; i++) {
            for (j = 0; j < COLS; j++) {
                if (grid[i][j].pos.x == player.pos.x && grid[i][j].pos.y == player.pos.y) {
                    alive = 0;  // Player dies
                }
            }
        }

        // Move player
        if (getchar() == 'a') {
            player.pos.x--;
        } else if (getchar() == 'd') {
            player.pos.x++;
        }
        if (player.pos.x < 0) {
            player.pos.x = 0;
        } else if (player.pos.x >= COLS) {
            player.pos.x = COLS - 1;
        }
    }

    printf("Game over!\n");
    return 0;
}