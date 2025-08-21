//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAP_WIDTH 20
#define MAP_HEIGHT 10
#define NUM_MONSTERS 5

typedef struct {
    char symbol;
    int x, y;
} Entity;

typedef struct {
    Entity player;
    Entity monsters[NUM_MONSTERS];
    char map[MAP_HEIGHT][MAP_WIDTH];
} Game;

void initializeGame(Game *game) {
    // Initialize player's position
    game->player.symbol = '@';
    game->player.x = MAP_WIDTH / 2;
    game->player.y = MAP_HEIGHT / 2;

    // Initialize map with walls and empty space
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            game->map[y][x] = (x == 0 || x == MAP_WIDTH - 1 || y == 0 || y == MAP_HEIGHT - 1) ? '#' : '.';
        }
    }

    // Place monsters at random positions
    for (int i = 0; i < NUM_MONSTERS; i++) {
        game->monsters[i].symbol = 'M';
        while (1) {
            game->monsters[i].x = rand() % (MAP_WIDTH - 2) + 1;
            game->monsters[i].y = rand() % (MAP_HEIGHT - 2) + 1;
            // Ensure monster does not spawn on top of player
            if (game->monsters[i].x != game->player.x || game->monsters[i].y != game->player.y) {
                break;
            }
        }
    }
}

void drawMap(const Game *game) {
    system("clear"); // Note: 'clear' command; make sure to use 'cls' for Windows

    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            if (x == game->player.x && y == game->player.y) {
                printf("%c", game->player.symbol);
            } else {
                int monsterFound = 0;
                for (int i = 0; i < NUM_MONSTERS; i++) {
                    if (game->monsters[i].x == x && game->monsters[i].y == y) {
                        printf("%c", game->monsters[i].symbol);
                        monsterFound = 1;
                        break;
                    }
                }
                if (!monsterFound) {
                    printf("%c", game->map[y][x]);
                }
            }
        }
        printf("\n");
    }
}

void movePlayer(Game *game, char direction) {
    int nextX = game->player.x;
    int nextY = game->player.y;

    switch (direction) {
        case 'w': nextY--; break; // Up
        case 's': nextY++; break; // Down
        case 'a': nextX--; break; // Left
        case 'd': nextX++; break; // Right
    }

    // Check for collision with walls
    if (nextX > 0 && nextX < MAP_WIDTH - 1 && nextY > 0 && nextY < MAP_HEIGHT - 1) {
        game->player.x = nextX;
        game->player.y = nextY;
    }
}

int main() {
    srand(time(NULL));
    Game game;
    char input;

    initializeGame(&game);

    while (1) {
        drawMap(&game);
        printf("Move (w/a/s/d) or quit (q): ");
        input = getchar();
        getchar(); // to consume the newline character

        if (input == 'q') {
            break;
        } else {
            movePlayer(&game, input);
        }
    }

    printf("Thanks for playing!\n");
    return 0;
}