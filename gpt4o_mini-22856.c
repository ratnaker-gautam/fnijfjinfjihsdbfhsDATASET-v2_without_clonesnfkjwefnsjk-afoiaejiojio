//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <stdbool.h>

#define MAP_WIDTH 20
#define MAP_HEIGHT 10
#define NUM_ROOMS 5

typedef struct {
    int x;
    int y;
} Position;

typedef struct {
    Position position;
    char symbol;
} Entity;

typedef struct {
    bool roomMap[MAP_WIDTH][MAP_HEIGHT];
    Entity player;
} Game;

void initializeGame(Game *game) {
    srand(time(NULL));
    for (int i = 0; i < MAP_WIDTH; i++) {
        for (int j = 0; j < MAP_HEIGHT; j++) {
            game->roomMap[i][j] = false;
        }
    }
    game->player.position.x = MAP_WIDTH / 2;
    game->player.position.y = MAP_HEIGHT / 2;
    game->player.symbol = '@';
}

void createRoom(Game *game, int startX, int startY, int width, int height) {
    for (int i = startX; i < startX + width; i++) {
        for (int j = startY; j < startY + height; j++) {
            if (i >= 0 && i < MAP_WIDTH && j >= 0 && j < MAP_HEIGHT) {
                game->roomMap[i][j] = true;
            }
        }
    }
}

void generateRooms(Game *game) {
    for (int i = 0; i < NUM_ROOMS; i++) {
        int width = rand() % 3 + 3;  // Random sizes from 3 to 5
        int height = rand() % 3 + 3;
        int startX = rand() % (MAP_WIDTH - width);
        int startY = rand() % (MAP_HEIGHT - height);
        createRoom(game, startX, startY, width, height);
    }
}

void renderGame(const Game *game) {
    for (int j = 0; j < MAP_HEIGHT; j++) {
        for (int i = 0; i < MAP_WIDTH; i++) {
            if (game->player.position.x == i && game->player.position.y == j) {
                putchar(game->player.symbol);
            } else if (game->roomMap[i][j]) {
                putchar('.');
            } else {
                putchar('#');
            }
        }
        putchar('\n');
    }
}

void handleInput(Game *game, char input) {
    switch (input) {
        case 'w': 
            if (game->player.position.y > 0) game->player.position.y--;
            break;
        case 's':
            if (game->player.position.y < MAP_HEIGHT - 1) game->player.position.y++;
            break;
        case 'a':
            if (game->player.position.x > 0) game->player.position.x--;
            break;
        case 'd':
            if (game->player.position.x < MAP_WIDTH - 1) game->player.position.x++;
            break;
        case 'q':
            exit(0);
        default:
            break;
    }
}

int main() {
    Game game;
    initializeGame(&game);
    generateRooms(&game);

    while (true) {
        system("clear");  // Clear the terminal screen
        renderGame(&game);
        char input = getchar();
        handleInput(&game, input);
        // Clear the input buffer
        while (getchar() != '\n');
    }

    return 0;
}