//GEMINI-pro DATASET v1.0 Category: Procedural Space Adventure ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAP_WIDTH 10
#define MAP_HEIGHT 10

typedef enum {
    TILE_EMPTY,
    TILE_WALL,
    TILE_PLAYER,
    TILE_ENEMY
} Tile;

typedef struct {
    int x;
    int y;
} Position;

Tile map[MAP_WIDTH][MAP_HEIGHT];

Position player_position;
Position enemy_position;

void initialize_map() {
    for (int i = 0; i < MAP_WIDTH; i++) {
        for (int j = 0; j < MAP_HEIGHT; j++) {
            if (i == 0 || i == MAP_WIDTH - 1 || j == 0 || j == MAP_HEIGHT - 1) {
                map[i][j] = TILE_WALL;
            } else {
                map[i][j] = TILE_EMPTY;
            }
        }
    }

    player_position.x = 1;
    player_position.y = 1;

    enemy_position.x = MAP_WIDTH - 2;
    enemy_position.y = MAP_HEIGHT - 2;
}

void print_map() {
    for (int i = 0; i < MAP_WIDTH; i++) {
        for (int j = 0; j < MAP_HEIGHT; j++) {
            switch (map[i][j]) {
                case TILE_EMPTY:
                    printf(" ");
                    break;
                case TILE_WALL:
                    printf("#");
                    break;
                case TILE_PLAYER:
                    printf("@");
                    break;
                case TILE_ENEMY:
                    printf("E");
                    break;
            }
        }
        printf("\n");
    }
}

void move_player(int direction) {
    switch (direction) {
        case 'w':
            if (map[player_position.x][player_position.y - 1] == TILE_EMPTY) {
                player_position.y--;
            }
            break;
        case 'a':
            if (map[player_position.x - 1][player_position.y] == TILE_EMPTY) {
                player_position.x--;
            }
            break;
        case 's':
            if (map[player_position.x][player_position.y + 1] == TILE_EMPTY) {
                player_position.y++;
            }
            break;
        case 'd':
            if (map[player_position.x + 1][player_position.y] == TILE_EMPTY) {
                player_position.x++;
            }
            break;
    }
}

void move_enemy() {
    int dx = player_position.x - enemy_position.x;
    int dy = player_position.y - enemy_position.y;

    if (abs(dx) > abs(dy)) {
        if (dx > 0) {
            if (map[enemy_position.x + 1][enemy_position.y] == TILE_EMPTY) {
                enemy_position.x++;
            }
        } else {
            if (map[enemy_position.x - 1][enemy_position.y] == TILE_EMPTY) {
                enemy_position.x--;
            }
        }
    } else {
        if (dy > 0) {
            if (map[enemy_position.x][enemy_position.y + 1] == TILE_EMPTY) {
                enemy_position.y++;
            }
        } else {
            if (map[enemy_position.x][enemy_position.y - 1] == TILE_EMPTY) {
                enemy_position.y--;
            }
        }
    }
}

int main() {
    srand(time(NULL));

    initialize_map();

    while (1) {
        print_map();

        char direction;
        scanf(" %c", &direction);

        move_player(direction);

        move_enemy();

        if (player_position.x == enemy_position.x && player_position.y == enemy_position.y) {
            printf("You lose!\n");
            break;
        }

        if (player_position.x == MAP_WIDTH - 2 && player_position.y == MAP_HEIGHT - 2) {
            printf("You win!\n");
            break;
        }
    }

    return 0;
}