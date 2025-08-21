//GEMINI-pro DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: grateful
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

//Map parameters
#define MAP_WIDTH 80
#define MAP_HEIGHT 25

//Player parameters
#define PLAYER_HEALTH 100
#define PLAYER_ATTACK 10

//Enemy parameters
#define ENEMY_COUNT 10
#define ENEMY_HEALTH 50
#define ENEMY_ATTACK 5

//Map tiles
enum Tile {
    FLOOR,
    WALL,
    DOOR
};

//Map data
struct Map {
    enum Tile tiles[MAP_HEIGHT][MAP_WIDTH];
    int width;
    int height;
};

//Player data
struct Player {
    int x;
    int y;
    int health;
    int attack;
};

//Enemy data
struct Enemy {
    int x;
    int y;
    int health;
    int attack;
};

//Function prototypes
void generateMap(struct Map *map);
void placePlayer(struct Map *map, struct Player *player);
void placeEnemies(struct Map *map, struct Enemy *enemies, int count);
void drawMap(struct Map *map);
void movePlayer(struct Map *map, struct Player *player, char direction);
void attackEnemy(struct Player *player, struct Enemy *enemy);
void enemyTurn(struct Map *map, struct Player *player, struct Enemy *enemies, int count);
int main();

//Function definitions

//Generate a random map
void generateMap(struct Map *map) {
    for (int y = 0; y < map->height; y++) {
        for (int x = 0; x < map->width; x++) {
            if (y == 0 || y == map->height - 1 || x == 0 || x == map->width - 1) {
                map->tiles[y][x] = WALL;
            } else {
                map->tiles[y][x] = FLOOR;
            }
        }
    }
    //Add some doors
    for (int i = 0; i < 10; i++) {
        int x = rand() % (map->width - 2) + 1;
        int y = rand() % (map->height - 2) + 1;
        map->tiles[y][x] = DOOR;
    }
}

//Place the player on the map
void placePlayer(struct Map *map, struct Player *player) {
    while (1) {
        player->x = rand() % (map->width - 2) + 1;
        player->y = rand() % (map->height - 2) + 1;
        if (map->tiles[player->y][player->x] == FLOOR) {
            break;
        }
    }
}

//Place enemies on the map
void placeEnemies(struct Map *map, struct Enemy *enemies, int count) {
    for (int i = 0; i < count; i++) {
        while (1) {
            enemies[i].x = rand() % (map->width - 2) + 1;
            enemies[i].y = rand() % (map->height - 2) + 1;
            if (map->tiles[enemies[i].y][enemies[i].x] == FLOOR) {
                break;
            }
        }
    }
}

//Draw the map
void drawMap(struct Map *map) {
    for (int y = 0; y < map->height; y++) {
        for (int x = 0; x < map->width; x++) {
            switch (map->tiles[y][x]) {
                case FLOOR:
                    printf(".");
                    break;
                case WALL:
                    printf("#");
                    break;
                case DOOR:
                    printf("+");
                    break;
            }
        }
        printf("\n");
    }
}

//Move the player
void movePlayer(struct Map *map, struct Player *player, char direction) {
    switch (direction) {
        case 'w':
            if (player->y > 0 && map->tiles[player->y - 1][player->x] != WALL) {
                player->y--;
            }
            break;
        case 's':
            if (player->y < map->height - 1 && map->tiles[player->y + 1][player->x] != WALL) {
                player->y++;
            }
            break;
        case 'a':
            if (player->x > 0 && map->tiles[player->y][player->x - 1] != WALL) {
                player->x--;
            }
            break;
        case 'd':
            if (player->x < map->width - 1 && map->tiles[player->y][player->x + 1] != WALL) {
                player->x++;
            }
            break;
    }
}

//Attack an enemy
void attackEnemy(struct Player *player, struct Enemy *enemy) {
    enemy->health -= player->attack;
    if (enemy->health <= 0) {
        enemy->health = 0;
        printf("You killed an enemy!\n");
    }
}

//Enemy turn
void enemyTurn(struct Map *map, struct Player *player, struct Enemy *enemies, int count) {
    for (int i = 0; i < count; i++) {
        //Move towards the player
        if (enemies[i].x < player->x) {
            if (map->tiles[enemies[i].y][enemies[i].x + 1] != WALL) {
                enemies[i].x++;
            }
        } else if (enemies[i].x > player->x) {
            if (map->tiles[enemies[i].y][enemies[i].x - 1] != WALL) {
                enemies[i].x--;
            }
        }
        if (enemies[i].y < player->y) {
            if (map->tiles[enemies[i].y + 1][enemies[i].x] != WALL) {
                enemies[i].y++;
            }
        } else if (enemies[i].y > player->y) {
            if (map->tiles[enemies[i].y - 1][enemies[i].x] != WALL) {
                enemies[i].y--;
            }
        }
        //Attack the player
        if (enemies[i].x == player->x && enemies[i].y == player->y) {
            player->health -= enemies[i].attack;
            if (player->health <= 0) {
                player->health = 0;
                printf("You died!\n");
            }
        }
    }
}

//Main function
int main() {
    srand(time(NULL));

    //Create the map
    struct Map map = {
        .width = MAP_WIDTH,
        .height = MAP_HEIGHT
    };
    generateMap(&map);

    //Create the player
    struct Player player = {
        .health = PLAYER_HEALTH,
        .attack = PLAYER_ATTACK
    };
    placePlayer(&map, &player);

    //Create the enemies
    struct Enemy enemies[ENEMY_COUNT];
    for (int i = 0; i < ENEMY_COUNT; i++) {
        enemies[i].health = ENEMY_HEALTH;
        enemies[i].attack = ENEMY_ATTACK;
    }
    placeEnemies(&map, enemies, ENEMY_COUNT);

    //Game loop
    while (player.health > 0) {
        //Draw the map
        drawMap(&map);

        //Get the player's input
        char input = getchar();

        //Move the player
        movePlayer(&map, &player, input);

        //Enemy turn
        enemyTurn(&map, &player, enemies, ENEMY_COUNT);
    }

    return 0;
}