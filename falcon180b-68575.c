//Falcon-180B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 45
#define TILE_SIZE 10

typedef struct {
    int x, y;
} Point;

typedef struct {
    char symbol;
    int color;
} Tile;

Tile wall = { '#', 0 };
Tile floor = { '.', 0 };
Tile player = { '@', 0 };

void init_map(Tile map[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            map[i][j] = wall;
        }
    }
}

void draw_map(Tile map[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", map[i][j].symbol);
        }
        printf("\n");
    }
}

void move_player(Tile map[HEIGHT][WIDTH], Point player_pos, Point dir) {
    int new_x = player_pos.x + dir.x;
    int new_y = player_pos.y + dir.y;

    if (map[new_y][new_x].symbol == '#') {
        return;
    }

    map[player_pos.y][player_pos.x] = floor;
    map[new_y][new_x] = player;

    player_pos.x = new_x;
    player_pos.y = new_y;
}

int main() {
    srand(time(NULL));

    Tile map[HEIGHT][WIDTH];
    init_map(map);

    Point player_pos = { 0, 0 };
    map[player_pos.y][player_pos.x] = player;

    while (1) {
        system("clear");
        draw_map(map);

        char input;
        scanf("%c", &input);

        switch (input) {
            case 'w':
                move_player(map, player_pos, (Point) { 0, -1 });
                break;
            case's':
                move_player(map, player_pos, (Point) { 0, 1 });
                break;
            case 'a':
                move_player(map, player_pos, (Point) { -1, 0 });
                break;
            case 'd':
                move_player(map, player_pos, (Point) { 1, 0 });
                break;
            default:
                continue;
        }
    }

    return 0;
}