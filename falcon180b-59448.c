//Falcon-180B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 20
#define NUM_ITEMS 10
#define NUM_ENEMIES 3
#define RANDOM_ROOM_CHANCE 30
#define RANDOM_ITEM_CHANCE 10
#define RANDOM_ENEMY_CHANCE 5

typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    char name[10];
    int value;
} Item;

typedef struct {
    char name[10];
    int attack;
    int defense;
} Enemy;

void generate_room(char *map[ROWS][COLS], Point player) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            map[i][j] = '#';
        }
    }
    map[player.y][player.x] = '@';
}

void generate_item(char *map[ROWS][COLS], Point item) {
    map[item.y][item.x] = '$';
}

void generate_enemy(char *map[ROWS][COLS], Point enemy) {
    map[enemy.y][enemy.x] = 'E';
}

int main() {
    srand(time(NULL));

    char map[ROWS][COLS];
    Point player = {0, 0};
    Point item = {0, 0};
    Point enemy = {0, 0};

    generate_room(map, player);

    int i, j;
    for (i = 0; i < NUM_ITEMS; i++) {
        do {
            item.x = rand() % COLS;
            item.y = rand() % ROWS;
        } while (item.x == player.x && item.y == player.y);

        if (map[item.y][item.x] == '#') {
            generate_item(map, item);
        }
    }

    for (i = 0; i < NUM_ENEMIES; i++) {
        do {
            enemy.x = rand() % COLS;
            enemy.y = rand() % ROWS;
        } while (enemy.x == player.x && enemy.y == player.y);

        if (map[enemy.y][enemy.x] == '#') {
            generate_enemy(map, enemy);
        }
    }

    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf("%c", map[i][j]);
        }
        printf("\n");
    }

    return 0;
}