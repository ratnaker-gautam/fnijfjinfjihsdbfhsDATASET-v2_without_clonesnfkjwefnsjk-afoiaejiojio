//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define WIDTH 20
#define HEIGHT 10

typedef struct {
    int x;
    int y;
} Player;

typedef struct {
    char tiles[HEIGHT][WIDTH];
    Player player;
} GameState;

void initializeGame(GameState *game) {
    srand(time(NULL));

    // Initialize player position
    game->player.x = rand() % WIDTH;
    game->player.y = rand() % HEIGHT;

    // Generate a peaceful forest with trees ('T') and flowers ('F')
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int randTile = rand() % 10;
            if (randTile < 3) {
                game->tiles[y][x] = 'F'; // Flowers
            } else if (randTile < 6) {
                game->tiles[y][x] = '.'; // Open space
            } else {
                game->tiles[y][x] = 'T'; // Trees
            }
        }
    }

    // Ensure player starts in open space
    game->tiles[game->player.y][game->player.x] = 'P';
}

void renderGame(const GameState *game) {
    printf("\033[H\033[J"); // Clear screen
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf("%c ", game->tiles[y][x]);
        }
        printf("\n");
    }
    printf("Use WASD to move (W: Up, A: Left, S: Down, D: Right) and Q to quit.\n");
}

void updateGameState(GameState *game, char input) {
    int newX = game->player.x;
    int newY = game->player.y;

    // Move player based on input
    switch (input) {
        case 'W': case 'w': newY--; break;  // Move up
        case 'A': case 'a': newX--; break;  // Move left
        case 'S': case 's': newY++; break;  // Move down
        case 'D': case 'd': newX++; break;  // Move right
        case 'Q': case 'q': exit(0);         // Quit
        default: return;                     // Invalid input
    }

    // Ensure new position is within bounds
    if (newX >= 0 && newX < WIDTH && newY >= 0 && newY < HEIGHT) {
        // Only move to an empty space or a flower
        if (game->tiles[newY][newX] == '.' || game->tiles[newY][newX] == 'F') {
            // Update previous tile to be empty
            game->tiles[game->player.y][game->player.x] = '.';
            // Update player position
            game->player.x = newX;
            game->player.y = newY;
            // Update new tile to be player
            game->tiles[game->player.y][game->player.x] = 'P';
        }
    }
}

int main() {
    GameState game;
    initializeGame(&game);

    char input;
    while (1) {
        renderGame(&game);
        printf("Enter your move: ");
        scanf(" %c", &input);
        updateGameState(&game, input);
    }

    return 0;
}