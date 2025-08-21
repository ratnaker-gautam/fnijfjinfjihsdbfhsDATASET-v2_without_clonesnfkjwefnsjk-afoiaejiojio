//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>
#include <string.h>

#define MAP_WIDTH 20
#define MAP_HEIGHT 10
#define NUM_MONSTERS 5
#define MAX_NAME_LENGTH 32

typedef struct {
    int x, y;
} Position;

typedef struct {
    char name[MAX_NAME_LENGTH];
    int health;
    Position pos;
} Player;

typedef struct {
    char name[MAX_NAME_LENGTH];
    int health;
    Position pos;
} Monster;

typedef struct {
    char tiles[MAP_HEIGHT][MAP_WIDTH];
    Monster monsters[NUM_MONSTERS];
    int monster_count;
} GameMap;

void initialize_map(GameMap *game_map) {
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            game_map->tiles[y][x] = '.';
        }
    }
    game_map->monster_count = 0;
}

void spawn_monster(GameMap *game_map, int index) {
    game_map->monsters[index].health = 20;
    sprintf(game_map->monsters[index].name, "Monster%d", index + 1);
    game_map->monsters[index].pos.x = rand() % MAP_WIDTH;
    game_map->monsters[index].pos.y = rand() % MAP_HEIGHT;

    while (game_map->tiles[game_map->monsters[index].pos.y][game_map->monsters[index].pos.x] != '.') {
        game_map->monsters[index].pos.x = rand() % MAP_WIDTH;
        game_map->monsters[index].pos.y = rand() % MAP_HEIGHT;
    }
    
    game_map->tiles[game_map->monsters[index].pos.y][game_map->monsters[index].pos.x] = 'M';
    game_map->monster_count++;
}

void print_map(GameMap *game_map, Player *player) {
    system("clear"); // Clear console (Linux specific)
    
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            if (x == player->pos.x && y == player->pos.y) {
                printf("P ");
            } else {
                printf("%c ", game_map->tiles[y][x]);
            }
        }
        printf("\n");
    }
    printf("Player Health: %d\n", player->health);
}

void move_player(Player *player, char direction) {
    switch (direction) {
        case 'w': // Up
            if (player->pos.y > 0) player->pos.y--;
            break;
        case 's': // Down
            if (player->pos.y < MAP_HEIGHT - 1) player->pos.y++;
            break;
        case 'a': // Left
            if (player->pos.x > 0) player->pos.x--;
            break;
        case 'd': // Right
            if (player->pos.x < MAP_WIDTH - 1) player->pos.x++;
            break;
        default:
            break;
    }
}

void check_monster_encounter(Player *player, GameMap *game_map) {
    for (int i = 0; i < game_map->monster_count; i++) {
        if (game_map->monsters[i].pos.x == player->pos.x && game_map->monsters[i].pos.y == player->pos.y) {
            player->health -= 5;
            game_map->monsters[i].health -= 5;
            printf("Encountered %s! Your health: %d\n", game_map->monsters[i].name, player->health);
            if (game_map->monsters[i].health <= 0) {
                game_map->tiles[game_map->monsters[i].pos.y][game_map->monsters[i].pos.x] = '.';
            }
            break;
        }
    }
}

int main() {
    srand(time(NULL));
    
    GameMap game_map;
    initialize_map(&game_map);

    Player player = {"Hero", 50, {1, 1}};
    
    for (int i = 0; i < NUM_MONSTERS; i++) {
        spawn_monster(&game_map, i);
    }

    char command;
    while (player.health > 0) {
        print_map(&game_map, &player);
        printf("Enter move (w/a/s/d): ");
        scanf(" %c", &command);
        
        move_player(&player, command);
        check_monster_encounter(&player, &game_map);
        
        if (player.health <= 0) {
            printf("You have been defeated! Game over.\n");
            break;
        }
    }

    return 0;
}