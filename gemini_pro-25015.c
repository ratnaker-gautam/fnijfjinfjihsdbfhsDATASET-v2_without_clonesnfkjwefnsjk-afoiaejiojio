//GEMINI-pro DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Dungeon dimensions
#define ROWS 10
#define COLS 10

// Player and enemy symbols
#define PLAYER '@'
#define ENEMY 'E'

// Random number generator
#define RAND(min, max) (rand() % (max - min + 1) + min)

// Dungeon structure
typedef struct Dungeon {
    char grid[ROWS][COLS];
    int player_x, player_y;
    int num_enemies;
} Dungeon;

// Enemy structure
typedef struct Enemy {
    int x, y;
} Enemy;

// Initialize the dungeon with random walls and enemies
void init_dungeon(Dungeon* dungeon) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            dungeon->grid[i][j] = RAND(0, 1) ? '#' : '.';
        }
    }

    // Randomly place the player in an open space
    do {
        dungeon->player_x = RAND(0, ROWS - 1);
        dungeon->player_y = RAND(0, COLS - 1);
    } while (dungeon->grid[dungeon->player_x][dungeon->player_y] != '.');

    // Randomly generate enemies
    dungeon->num_enemies = RAND(1, 5);
    for (int i = 0; i < dungeon->num_enemies; i++) {
        Enemy enemy = {
            .x = RAND(0, ROWS - 1),
            .y = RAND(0, COLS - 1)
        };

        // Ensure enemy doesn't spawn on player or wall
        while (dungeon->grid[enemy.x][enemy.y] != '.' ||
               (enemy.x == dungeon->player_x && enemy.y == dungeon->player_y)) {
            enemy.x = RAND(0, ROWS - 1);
            enemy.y = RAND(0, COLS - 1);
        }

        dungeon->grid[enemy.x][enemy.y] = ENEMY;
    }
}

// Draw the dungeon
void draw_dungeon(Dungeon* dungeon) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (i == dungeon->player_x && j == dungeon->player_y) {
                printf("%c", PLAYER);
            } else {
                printf("%c", dungeon->grid[i][j]);
            }
        }
        printf("\n");
    }
}

// Check if the player has won or lost
int is_game_over(Dungeon* dungeon) {
    // Check if the player has collected all enemies
    int enemies_left = 0;
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (dungeon->grid[i][j] == ENEMY) {
                enemies_left++;
            }
        }
    }
    if (enemies_left == 0) {
        return 1; // Player has won
    }

    // Check if the player has been killed by an enemy
    if (dungeon->grid[dungeon->player_x][dungeon->player_y] == ENEMY) {
        return -1; // Player has lost
    }

    return 0; // Game is still ongoing
}

// Handle player input
void handle_input(Dungeon* dungeon) {
    char input = getchar();

    switch (input) {
        case 'w':
            if (dungeon->grid[dungeon->player_x - 1][dungeon->player_y] == '.') {
                dungeon->grid[dungeon->player_x][dungeon->player_y] = '.';
                dungeon->player_x--;
                dungeon->grid[dungeon->player_x][dungeon->player_y] = PLAYER;
            }
            break;
        case 'a':
            if (dungeon->grid[dungeon->player_x][dungeon->player_y - 1] == '.') {
                dungeon->grid[dungeon->player_x][dungeon->player_y] = '.';
                dungeon->player_y--;
                dungeon->grid[dungeon->player_x][dungeon->player_y] = PLAYER;
            }
            break;
        case 's':
            if (dungeon->grid[dungeon->player_x + 1][dungeon->player_y] == '.') {
                dungeon->grid[dungeon->player_x][dungeon->player_y] = '.';
                dungeon->player_x++;
                dungeon->grid[dungeon->player_x][dungeon->player_y] = PLAYER;
            }
            break;
        case 'd':
            if (dungeon->grid[dungeon->player_x][dungeon->player_y + 1] == '.') {
                dungeon->grid[dungeon->player_x][dungeon->player_y] = '.';
                dungeon->player_y++;
                dungeon->grid[dungeon->player_x][dungeon->player_y] = PLAYER;
            }
            break;
        case 'q':
            exit(0); // Quit the game
            break;
        default:
            break;
    }
}

// Move enemies towards the player
void move_enemies(Dungeon* dungeon) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (dungeon->grid[i][j] == ENEMY) {
                int dx = dungeon->player_x - i;
                int dy = dungeon->player_y - j;

                // Move towards the player in the smallest direction
                if (abs(dx) > abs(dy)) {
                    if (dx > 0) {
                        if (dungeon->grid[i + 1][j] == '.') {
                            dungeon->grid[i][j] = '.';
                            dungeon->grid[i + 1][j] = ENEMY;
                        }
                    } else if (dx < 0) {
                        if (dungeon->grid[i - 1][j] == '.') {
                            dungeon->grid[i][j] = '.';
                            dungeon->grid[i - 1][j] = ENEMY;
                        }
                    }
                } else {
                    if (dy > 0) {
                        if (dungeon->grid[i][j + 1] == '.') {
                            dungeon->grid[i][j] = '.';
                            dungeon->grid[i][j + 1] = ENEMY;
                        }
                    } else if (dy < 0) {
                        if (dungeon->grid[i][j - 1] == '.') {
                            dungeon->grid[i][j] = '.';
                            dungeon->grid[i][j - 1] = ENEMY;
                        }
                    }
                }
            }
        }
    }
}

int main() {
    // Initialize random number generator
    srand(time(NULL));

    // Create a new dungeon
    Dungeon dungeon = {
        .num_enemies = 0,
        .player_x = 0,
        .player_y = 0,
        .grid = {{0}}
    };

    // Initialize the dungeon with random walls and enemies
    init_dungeon(&dungeon);

    // Main game loop
    while (1) {
        // Draw the dungeon
        draw_dungeon(&dungeon);

        // Check if the game is over
        int game_over = is_game_over(&dungeon);
        if (game_over == 1) {
            printf("You win!\n");
            break;
        } else if (game_over == -1) {
            printf("You lose!\n");
            break;
        }

        // Handle player input
        handle_input(&dungeon);

        // Move enemies towards the player
        move_enemies(&dungeon);
    }

    return 0;
}