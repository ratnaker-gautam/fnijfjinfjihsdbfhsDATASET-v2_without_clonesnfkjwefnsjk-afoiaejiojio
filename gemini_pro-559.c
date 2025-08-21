//GEMINI-pro DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: Donald Knuth
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

// Map size
#define MAP_WIDTH 80
#define MAP_HEIGHT 25

// Tile types
#define TILE_FLOOR '.'
#define TILE_WALL '#'
#define TILE_PLAYER '@'
#define TILE_ENEMY 'E'

// Player stats
#define PLAYER_HP 100

// Enemy stats
#define ENEMY_HP 50

// Structs
typedef struct {
    int x;
    int y;
    int hp;
} Entity;

typedef struct {
    char tiles[MAP_WIDTH][MAP_HEIGHT];
    Entity player;
    Entity enemies[10]; // 10 enemies max
    int num_enemies;
} Map;

// Functions
void generate_map(Map *map);
void print_map(Map *map);
void move_player(Map *map, int dx, int dy);
void move_enemies(Map *map);
int check_collisions(Map *map);
void game_loop(Map *map);

int main() {
    // Initialize random seed
    srand(time(NULL));

    // Create map
    Map map;
    generate_map(&map);

    // Game loop
    game_loop(&map);

    return 0;
}

void generate_map(Map *map) {
    // Fill map with walls
    for (int x = 0; x < MAP_WIDTH; x++) {
        for (int y = 0; y < MAP_HEIGHT; y++) {
            map->tiles[x][y] = TILE_WALL;
        }
    }

    // Create rooms
    for (int i = 0; i < 10; i++) {
        int x = rand() % MAP_WIDTH;
        int y = rand() % MAP_HEIGHT;
        int width = rand() % 10 + 5;
        int height = rand() % 10 + 5;

        for (int j = x; j < x + width; j++) {
            for (int k = y; k < y + height; k++) {
                map->tiles[j][k] = TILE_FLOOR;
            }
        }
    }

    // Place player
    map->player.x = MAP_WIDTH / 2;
    map->player.y = MAP_HEIGHT / 2;
    map->player.hp = PLAYER_HP;

    // Place enemies
    map->num_enemies = 0;
    for (int i = 0; i < 10; i++) {
        int x = rand() % MAP_WIDTH;
        int y = rand() % MAP_HEIGHT;

        if (map->tiles[x][y] == TILE_FLOOR && x != map->player.x && y != map->player.y) {
            map->enemies[map->num_enemies].x = x;
            map->enemies[map->num_enemies].y = y;
            map->enemies[map->num_enemies].hp = ENEMY_HP;
            map->num_enemies++;
        }
    }
}

void print_map(Map *map) {
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            if (x == map->player.x && y == map->player.y) {
                printf("%c", TILE_PLAYER);
            } else if (map->tiles[x][y] == TILE_WALL) {
                printf("%c", TILE_WALL);
            } else {
                int enemy_found = 0;
                for (int i = 0; i < map->num_enemies; i++) {
                    if (x == map->enemies[i].x && y == map->enemies[i].y) {
                        printf("%c", TILE_ENEMY);
                        enemy_found = 1;
                        break;
                    }
                }
                if (!enemy_found) {
                    printf("%c", TILE_FLOOR);
                }
            }
        }
        printf("\n");
    }
}

void move_player(Map *map, int dx, int dy) {
    // Check if player can move in that direction
    if (map->tiles[map->player.x + dx][map->player.y + dy] == TILE_FLOOR) {
        // Move player
        map->player.x += dx;
        map->player.y += dy;
    }
}

void move_enemies(Map *map) {
    for (int i = 0; i < map->num_enemies; i++) {
        // Choose a random direction
        int dx = rand() % 3 - 1;
        int dy = rand() % 3 - 1;

        // Check if enemy can move in that direction
        if (map->tiles[map->enemies[i].x + dx][map->enemies[i].y + dy] == TILE_FLOOR) {
            // Move enemy
            map->enemies[i].x += dx;
            map->enemies[i].y += dy;
        }
    }
}

int check_collisions(Map *map) {
    // Check if player has collided with an enemy
    for (int i = 0; i < map->num_enemies; i++) {
        if (map->player.x == map->enemies[i].x && map->player.y == map->enemies[i].y) {
            // Player has collided with an enemy
            map->player.hp -= 10;
            return 1;
        }
    }

    // Check if player has collided with a wall
    if (map->tiles[map->player.x][map->player.y] == TILE_WALL) {
        // Player has collided with a wall
        return 1;
    }

    // No collisions
    return 0;
}

void game_loop(Map *map) {
    // Game loop
    while (1) {
        // Print map
        print_map(map);

        // Get player input
        char input = getchar();

        // Move player
        switch (input) {
            case 'w':
                move_player(map, 0, -1);
                break;
            case 'a':
                move_player(map, -1, 0);
                break;
            case 's':
                move_player(map, 0, 1);
                break;
            case 'd':
                move_player(map, 1, 0);
                break;
            case 'q':
                exit(0);
                break;
        }

        // Move enemies
        move_enemies(map);

        // Check collisions
        if (check_collisions(map)) {
            // Collision detected
            break;
        }
    }

    // Game over
    printf("Game over!\n");
}