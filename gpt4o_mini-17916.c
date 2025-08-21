//GPT-4o-mini DATASET v1.0 Category: Game ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 10
#define HEIGHT 10

typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    char grid[HEIGHT][WIDTH];
    Point player;
    Point treasure;
} Game;

void initializeGame(Game *game) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            game->grid[i][j] = '.';
        }
    }
    game->player.x = 0;
    game->player.y = 0;
    game->grid[game->player.y][game->player.x] = 'P';

    // Set the treasure in a random location
    do {
        game->treasure.x = rand() % WIDTH;
        game->treasure.y = rand() % HEIGHT;
    } while (game->treasure.x == game->player.x && game->treasure.y == game->player.y);
  
    game->grid[game->treasure.y][game->treasure.x] = 'T';
}

void printGame(const Game *game) {
    printf("\n");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c ", game->grid[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

void updatePlayerPosition(Game *game, int newX, int newY) {
    if (newX >= 0 && newX < WIDTH && newY >= 0 && newY < HEIGHT) {
        game->grid[game->player.y][game->player.x] = '.';
        game->player.x = newX;
        game->player.y = newY;
        game->grid[game->player.y][game->player.x] = 'P';
    }
}

int checkTreasureFound(const Game *game) {
    return game->player.x == game->treasure.x && game->player.y == game->treasure.y;
}

void gameLoop(Game *game) {
    char input;
    while (1) {
        printGame(game);
        printf("Move (WASD): ");
        scanf(" %c", &input);

        switch (input) {
            case 'w': case 'W':
                updatePlayerPosition(game, game->player.x, game->player.y - 1);
                break;
            case 's': case 'S':
                updatePlayerPosition(game, game->player.x, game->player.y + 1);
                break;
            case 'a': case 'A':
                updatePlayerPosition(game, game->player.x - 1, game->player.y);
                break;
            case 'd': case 'D':
                updatePlayerPosition(game, game->player.x + 1, game->player.y);
                break;
            default:
                printf("Invalid move! Use WASD.\n");
                continue;
        }

        if (checkTreasureFound(game)) {
            printGame(game);
            printf("Congratulations! You found the treasure!\n");
            break;
        }
    }
}

int main() {
    srand(time(NULL));

    Game game;
    initializeGame(&game);
    gameLoop(&game);

    return 0;
}