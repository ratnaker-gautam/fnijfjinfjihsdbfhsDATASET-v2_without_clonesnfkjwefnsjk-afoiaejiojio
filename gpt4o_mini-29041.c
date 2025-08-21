//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAP_WIDTH 20
#define MAP_HEIGHT 10
#define NUM_TILES (MAP_WIDTH * MAP_HEIGHT)

typedef struct {
    int x;
    int y;
} Player;

typedef struct {
    char map[MAP_HEIGHT][MAP_WIDTH];
    Player player;
} Game;

void init_game(Game* game) {
    srand(time(0));

    // Initialize map with walls and empty spaces
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            if (rand() % 2 == 0) {
                game->map[y][x] = '#'; // Wall
            } else {
                game->map[y][x] = '.'; // Empty space
            }
        }
    }

    // Place player at a random empty space
    do {
        game->player.x = rand() % MAP_WIDTH;
        game->player.y = rand() % MAP_HEIGHT;
    } while (game->map[game->player.y][game->player.x] != '.');

    game->map[game->player.y][game->player.x] = '@'; // Player
}

void print_map(Game* game) {
    system("clear"); // Use "clear" command to clear screen in Linux
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            putchar(game->map[y][x]);
        }
        putchar('\n');
    }
}

void move_player(Game* game, int dx, int dy) {
    int new_x = game->player.x + dx;
    int new_y = game->player.y + dy;

    if (new_x >= 0 && new_x < MAP_WIDTH && new_y >= 0 && new_y < MAP_HEIGHT && game->map[new_y][new_x] != '#') {
        // Move player to new position
        game->map[game->player.y][game->player.x] = '.'; // Leave empty space
        game->player.x = new_x;
        game->player.y = new_y;
        game->map[game->player.y][game->player.x] = '@'; // Update player position
    }
}

int main() {
    Game game;
    init_game(&game);
    
    char command;
    while (1) {
        print_map(&game);
        printf("Move (W/A/S/D) or Quit (Q): ");
        command = getchar();
        getchar(); // Clear newline character from input buffer

        if (command == 'Q' || command == 'q') {
            break;
        }

        switch (command) {
            case 'W': case 'w':
                move_player(&game, 0, -1);
                break;
            case 'A': case 'a':
                move_player(&game, -1, 0);
                break;
            case 'S': case 's':
                move_player(&game, 0, 1);
                break;
            case 'D': case 'd':
                move_player(&game, 1, 0);
                break;
            default:
                printf("Invalid command!\n");
                break;
        }
    }

    return 0;
}