//GEMINI-pro DATASET v1.0 Category: Terminal Based Game ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAP_WIDTH 80
#define MAP_HEIGHT 25

typedef struct {
    int x, y;
} Point;

typedef struct {
    Point pos;
    int dir; // 0: up, 1: right, 2: down, 3: left
} Player;

typedef struct {
    Point pos;
    int type; // 0: wall, 1: food, 2: poison
} Tile;

Tile map[MAP_HEIGHT][MAP_WIDTH];
Player player;

void init_map() {
    for (int i = 0; i < MAP_HEIGHT; i++) {
        for (int j = 0; j < MAP_WIDTH; j++) {
            map[i][j].type = (i == 0 || i == MAP_HEIGHT - 1 || j == 0 || j == MAP_WIDTH - 1) ? 0 : 1;
        }
    }
}

void init_player() {
    player.pos.x = MAP_WIDTH / 2;
    player.pos.y = MAP_HEIGHT / 2;
    player.dir = 0;
}

void draw_map() {
    for (int i = 0; i < MAP_HEIGHT; i++) {
        for (int j = 0; j < MAP_WIDTH; j++) {
            switch (map[i][j].type) {
                case 0: printf("#"); break;
                case 1: printf("."); break;
                case 2: printf("!"); break;
            }
        }
        printf("\n");
    }
    printf("Player: (%d, %d)\n", player.pos.x, player.pos.y);
}

void move_player(int dir) {
    if (dir == 0) player.pos.y--;
    else if (dir == 1) player.pos.x++;
    else if (dir == 2) player.pos.y++;
    else if (dir == 3) player.pos.x--;
    if (player.pos.x < 0) player.pos.x = MAP_WIDTH - 1;
    else if (player.pos.x >= MAP_WIDTH) player.pos.x = 0;
    if (player.pos.y < 0) player.pos.y = MAP_HEIGHT - 1;
    else if (player.pos.y >= MAP_HEIGHT) player.pos.y = 0;
}

int main() {
    srand(time(NULL));

    init_map();
    init_player();

    while (1) {
        draw_map();

        int input = getchar();
        if (input == 'w') move_player(0);
        else if (input == 'd') move_player(1);
        else if (input == 's') move_player(2);
        else if (input == 'a') move_player(3);
        else if (input == 'q') break;
    }

    return 0;
}