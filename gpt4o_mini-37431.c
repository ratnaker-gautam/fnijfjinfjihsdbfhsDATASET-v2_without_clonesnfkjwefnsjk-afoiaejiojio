//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define DUNGEON_WIDTH 20
#define DUNGEON_HEIGHT 10
#define MAX_MONSTERS 5
#define PLAYER_SYMBOL '@'
#define TREASURE_SYMBOL '$'
#define MONSTER_SYMBOL 'M'
#define EMPTY_SYMBOL '.'

typedef struct {
    int x, y;
} Position;

typedef struct {
    Position pos;
    int health;
} Player;

typedef struct {
    Position pos;
    int health;
} Monster;

typedef struct {
    Player player;
    Monster monsters[MAX_MONSTERS];
    int monster_count;
    char dungeon[DUNGEON_HEIGHT][DUNGEON_WIDTH];
} Game;

void initialize_dungeon(Game *game) {
    for (int y = 0; y < DUNGEON_HEIGHT; y++) {
        for (int x = 0; x < DUNGEON_WIDTH; x++) {
            game->dungeon[y][x] = EMPTY_SYMBOL;
        }
    }
}

void place_player(Game *game) {
    game->player.pos.x = rand() % DUNGEON_WIDTH;
    game->player.pos.y = rand() % DUNGEON_HEIGHT;
    game->dungeon[game->player.pos.y][game->player.pos.x] = PLAYER_SYMBOL;
}

void place_treasures(Game *game, int count) {
    for (int i = 0; i < count; i++) {
        int x, y;
        do {
            x = rand() % DUNGEON_WIDTH;
            y = rand() % DUNGEON_HEIGHT;
        } while (game->dungeon[y][x] != EMPTY_SYMBOL);
        game->dungeon[y][x] = TREASURE_SYMBOL;
    }
}

void place_monsters(Game *game, int count) {
    game->monster_count = count;
    for (int i = 0; i < count; i++) {
        int x, y;
        do {
            x = rand() % DUNGEON_WIDTH;
            y = rand() % DUNGEON_HEIGHT;
        } while (game->dungeon[y][x] != EMPTY_SYMBOL);
        game->monsters[i].pos.x = x;
        game->monsters[i].pos.y = y;
        game->monsters[i].health = 2; // Simple health value
        game->dungeon[y][x] = MONSTER_SYMBOL;
    }
}

void print_dungeon(const Game *game) {
    printf("\nDungeon:\n");
    for (int y = 0; y < DUNGEON_HEIGHT; y++) {
        for (int x = 0; x < DUNGEON_WIDTH; x++) {
            printf("%c ", game->dungeon[y][x]);
        }
        printf("\n");
    }
}

void move_player(Game *game, int dx, int dy) {
    int new_x = game->player.pos.x + dx;
    int new_y = game->player.pos.y + dy;

    // Check bounds
    if (new_x >= 0 && new_x < DUNGEON_WIDTH && new_y >= 0 && new_y < DUNGEON_HEIGHT) {
        game->dungeon[game->player.pos.y][game->player.pos.x] = EMPTY_SYMBOL;
        game->player.pos.x = new_x;
        game->player.pos.y = new_y;
        game->dungeon[new_y][new_x] = PLAYER_SYMBOL;
    }
}

int main() {
    srand(time(NULL));
    Game game;
    initialize_dungeon(&game);

    // Setup player, treasures, and monsters
    place_player(&game);
    place_treasures(&game, 3);
    place_monsters(&game, MAX_MONSTERS);

    char command;
    while (1) {
        print_dungeon(&game);
        printf("Enter command (WASD to move, Q to quit): ");
        scanf(" %c", &command);
        switch (command) {
            case 'w':
            case 'W': move_player(&game, 0, -1); break;
            case 'a':
            case 'A': move_player(&game, -1, 0); break;
            case 's':
            case 'S': move_player(&game, 0, 1); break;
            case 'd':
            case 'D': move_player(&game, 1, 0); break;
            case 'q':
            case 'Q': printf("Exiting the game.\n"); return 0;
            default: printf("Invalid command! Use WASD to move.\n"); break;
        }
    }

    return 0;
}