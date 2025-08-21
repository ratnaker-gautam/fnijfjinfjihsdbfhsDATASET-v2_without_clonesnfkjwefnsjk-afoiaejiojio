//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAP_WIDTH 20
#define MAP_HEIGHT 10
#define NUM_ROOMS 5
#define ROOM_WIDTH 5
#define ROOM_HEIGHT 5
#define PLAYER_SYMBOL '@'
#define TILE_EMPTY '.'
#define TILE_WALL '#'

typedef struct {
    int x, y;
} Position;

typedef struct {
    char map[MAP_HEIGHT][MAP_WIDTH];
    Position player;
} Game;

void initialize_map(Game *game) {
    for (int i = 0; i < MAP_HEIGHT; i++) {
        for (int j = 0; j < MAP_WIDTH; j++) {
            game->map[i][j] = TILE_WALL; // Fill with walls
        }
    }
}

void place_rooms(Game *game) {
    srand(time(NULL));
    for (int r = 0; r < NUM_ROOMS; r++) {
        int room_x = rand() % (MAP_WIDTH - ROOM_WIDTH - 1) + 1; // ensure bounds
        int room_y = rand() % (MAP_HEIGHT - ROOM_HEIGHT - 1) + 1;

        for (int i = 0; i < ROOM_HEIGHT; i++) {
            for (int j = 0; j < ROOM_WIDTH; j++) {
                game->map[room_y + i][room_x + j] = TILE_EMPTY; // Create a room
            }
        }
    }
}

void place_player(Game *game) {
    game->player.x = rand() % (MAP_WIDTH - 2) + 1;
    game->player.y = rand() % (MAP_HEIGHT - 2) + 1;
    game->map[game->player.y][game->player.x] = PLAYER_SYMBOL;
}

void draw_map(Game *game) {
    for (int i = 0; i < MAP_HEIGHT; i++) {
        for (int j = 0; j < MAP_WIDTH; j++) {
            putchar(game->map[i][j]);
        }
        putchar('\n');
    }
}

void move_player(Game *game, int dx, int dy) {
    int new_x = game->player.x + dx;
    int new_y = game->player.y + dy;

    if (game->map[new_y][new_x] != TILE_WALL) {
        game->map[game->player.y][game->player.x] = TILE_EMPTY; // Clear old position
        game->player.x = new_x;
        game->player.y = new_y;
        game->map[game->player.y][game->player.x] = PLAYER_SYMBOL; // Update player position
    }
}

int main() {
    Game game;
    initialize_map(&game);
    place_rooms(&game);
    place_player(&game);

    char command;
    while (1) {
        system("clear"); // Clear the terminal (Linux)
        draw_map(&game);
        printf("Use WASD to move (q to quit): ");
        command = getchar();
        getchar(); // Consume the newline character

        if (command == 'q') {
            break; // Exit the game
        } else if (command == 'w') {
            move_player(&game, 0, -1);
        } else if (command == 's') {
            move_player(&game, 0, 1);
        } else if (command == 'a') {
            move_player(&game, -1, 0);
        } else if (command == 'd') {
            move_player(&game, 1, 0);
        }
    }

    printf("Thanks for playing!\n");
    return 0;
}