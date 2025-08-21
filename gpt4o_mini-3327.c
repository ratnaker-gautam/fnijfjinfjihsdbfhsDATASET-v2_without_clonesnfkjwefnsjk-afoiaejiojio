//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10
#define TREASURE 'T'
#define ENEMY 'E'
#define PLAYER '@'
#define EMPTY '.'

typedef struct {
    int x;
    int y;
} Player;

typedef struct {
    char grid[HEIGHT][WIDTH];
    Player player;
} Game;

void initializeGame(Game* game) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            game->grid[i][j] = EMPTY;
        }
    }
    
    game->player.x = WIDTH / 2;
    game->player.y = HEIGHT / 2;
    game->grid[game->player.y][game->player.x] = PLAYER;

    // Place treasure
    int treasureX, treasureY;
    do {
        treasureX = rand() % WIDTH;
        treasureY = rand() % HEIGHT;
    } while (game->grid[treasureY][treasureX] != EMPTY);
    game->grid[treasureY][treasureX] = TREASURE;

    // Place enemy
    for (int i = 0; i < 3; i++) {
        int enemyX, enemyY;
        do {
            enemyX = rand() % WIDTH;
            enemyY = rand() % HEIGHT;
        } while (game->grid[enemyY][enemyX] != EMPTY);
        game->grid[enemyY][enemyX] = ENEMY;
    }
}

void printGame(const Game* game) {
    system("clear");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c ", game->grid[i][j]);
        }
        printf("\n");
    }
}

void movePlayer(Game* game, int dx, int dy) {
    int newX = game->player.x + dx;
    int newY = game->player.y + dy;

    if (newX >= 0 && newX < WIDTH && newY >= 0 && newY < HEIGHT) {
        char destination = game->grid[newY][newX];

        if (destination == EMPTY || destination == TREASURE) {
            game->grid[game->player.y][game->player.x] = EMPTY;
            game->player.x = newX;
            game->player.y = newY;
            game->grid[newY][newX] = PLAYER;

            if (destination == TREASURE) {
                printf("Congratulations! You found the treasure!\n");
                exit(0); // Ends the game when treasure is found
            }
        } else if (destination == ENEMY) {
            printf("You've encountered an enemy! Game over.\n");
            exit(0); // Ends the game when an enemy is encountered
        }
    }
}

int main() {
    srand(time(NULL));
    Game game;
    initializeGame(&game);

    while (1) {
        printGame(&game);
        char move;
        printf("Move (WASD): ");
        scanf(" %c", &move);

        switch (move) {
            case 'w': movePlayer(&game, 0, -1); break; // Up
            case 's': movePlayer(&game, 0, 1); break;  // Down
            case 'a': movePlayer(&game, -1, 0); break; // Left
            case 'd': movePlayer(&game, 1, 0); break;  // Right
            default: printf("Invalid move. Please use W, A, S, D.\n");
        }
    }

    return 0;
}