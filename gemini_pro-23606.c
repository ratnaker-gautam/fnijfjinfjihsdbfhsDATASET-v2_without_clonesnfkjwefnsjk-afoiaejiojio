//GEMINI-pro DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: futuristic
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 24

char map[HEIGHT][WIDTH];

typedef struct {
    int x;
    int y;
} pos;

typedef struct {
    pos pos;
    int hp;
    int atk;
    int def;
} entity;

entity player;

void init_map() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            map[y][x] = '.';
        }
    }
}

void gen_map() {
    int num_rooms = rand() % 10 + 5;
    for (int i = 0; i < num_rooms; i++) {
        int x1 = rand() % WIDTH;
        int y1 = rand() % HEIGHT;
        int x2 = rand() % (WIDTH - x1) + x1;
        int y2 = rand() % (HEIGHT - y1) + y1;
        for (int y = y1; y <= y2; y++) {
            for (int x = x1; x <= x2; x++) {
                map[y][x] = ' ';
            }
        }
    }
}

void init_player() {
    player.pos.x = WIDTH / 2;
    player.pos.y = HEIGHT / 2;
    player.hp = 100;
    player.atk = 10;
    player.def = 5;
}

void draw_map() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf("%c", map[y][x]);
        }
        printf("\n");
    }
}

void move_player(int dx, int dy) {
    player.pos.x += dx;
    player.pos.y += dy;
    if (player.pos.x < 0) player.pos.x = 0;
    if (player.pos.x >= WIDTH) player.pos.x = WIDTH - 1;
    if (player.pos.y < 0) player.pos.y = 0;
    if (player.pos.y >= HEIGHT) player.pos.y = HEIGHT - 1;
}

int main() {
    srand(time(NULL));
    init_map();
    gen_map();
    init_player();
    draw_map();
    while (1) {
        char input = getchar();
        switch (input) {
            case 'w':
                move_player(0, -1);
                break;
            case 'a':
                move_player(-1, 0);
                break;
            case 's':
                move_player(0, 1);
                break;
            case 'd':
                move_player(1, 0);
                break;
            case 'q':
                return 0;
        }
        draw_map();
    }
    return 0;
}