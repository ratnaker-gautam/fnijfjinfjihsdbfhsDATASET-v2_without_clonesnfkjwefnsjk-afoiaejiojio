//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define WIDTH 20
#define HEIGHT 10
#define DUNGEON_TILES 3

typedef enum { EMPTY, WALL, PLAYER, ENEMY } Tile;

typedef struct {
    int x;
    int y;
} Player;

typedef struct {
    Player player;
    Tile dungeon[HEIGHT][WIDTH];
} Game;

void initialize_dungeon(Game *game) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (rand() % 5 == 0) {
                game->dungeon[y][x] = WALL;
            } else {
                game->dungeon[y][x] = EMPTY;
            }
        }
    }
    game->player.x = 1;
    game->player.y = 1;
    game->dungeon[game->player.y][game->player.x] = PLAYER;
}

void print_dungeon(Game *game) {
    system("clear");
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            switch (game->dungeon[y][x]) {
                case WALL: putchar('#'); break;
                case PLAYER: putchar('@'); break;
                case EMPTY: putchar('.'); break;
                case ENEMY: putchar('E'); break;
            }
        }
        putchar('\n');
    }
}

void place_enemy(Game *game) {
    int enemyCount = rand() % 5 + 1; // Random number of enemies
    for (int i = 0; i < enemyCount; i++) {
        int enemy_x, enemy_y;
        do {
            enemy_x = rand() % (WIDTH - 2) + 1;
            enemy_y = rand() % (HEIGHT - 2) + 1;
        } while (game->dungeon[enemy_y][enemy_x] != EMPTY);
        game->dungeon[enemy_y][enemy_x] = ENEMY;
    }
}

void move_player(Game *game, int dx, int dy) {
    int new_x = game->player.x + dx;
    int new_y = game->player.y + dy;
    
    if (new_x < 0 || new_x >= WIDTH || new_y < 0 || new_y >= HEIGHT || game->dungeon[new_y][new_x] == WALL) {
        return; // Invalid move
    }

    game->dungeon[game->player.y][game->player.x] = EMPTY; // Leave previous position
    game->player.x = new_x;
    game->player.y = new_y;
    game->dungeon[new_y][new_x] = PLAYER; // Move player to new position
}

void game_loop(Game *game) {
    char input;
    while (1) {
        print_dungeon(game);
        printf("Move (WASD): ");
        scanf(" %c", &input);
        
        switch (input) {
            case 'w': move_player(game, 0, -1); break;
            case 's': move_player(game, 0, 1); break;
            case 'a': move_player(game, -1, 0); break;
            case 'd': move_player(game, 1, 0); break;
            case 'q': return; // Quit
        }
    }
}

int main() {
    srand(time(NULL));
    Game game;

    initialize_dungeon(&game);
    place_enemy(&game);
    game_loop(&game);

    return 0;
}