//Falcon-180B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25
#define MAX_ROOMS 100
#define MAX_MONSTERS 50
#define MAX_ITEMS 100
#define PLAYER_SPEED 3
#define MONSTER_SPEED 2

typedef struct {
    int x, y;
    char symbol;
} Point;

typedef struct {
    Point position;
    char symbol;
} Entity;

typedef struct {
    Entity player;
    Entity monsters[MAX_MONSTERS];
    Entity items[MAX_ITEMS];
} GameState;

void generate_dungeon(GameState *game) {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            game->player.position.x = j;
            game->player.position.y = i;
            game->player.symbol = '@';
            game->items[0].position.x = rand() % WIDTH;
            game->items[0].position.y = rand() % HEIGHT;
            game->items[0].symbol = '!';
        }
    }
}

void print_dungeon(GameState *game) {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            if (game->player.position.x == j && game->player.position.y == i) {
                printf("@");
            } else if (game->items[0].position.x == j && game->items[0].position.y == i) {
                printf("!");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int main() {
    GameState game;
    srand(time(0));
    generate_dungeon(&game);
    print_dungeon(&game);
    return 0;
}