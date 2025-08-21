//GEMINI-pro DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

int map[HEIGHT][WIDTH];

typedef struct {
    int x, y;
} player;

player you;

void generate_map() {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            map[i][j] = (rand() % 100 < 20) ? 1 : 0;
        }
    }
}

void draw_map() {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            printf("%c", map[i][j] ? '#' : '.');
        }
        printf("\n");
    }
}

void place_player() {
    you.x = rand() % WIDTH;
    you.y = rand() % HEIGHT;
}

void move_player(int dx, int dy) {
    if (map[you.y + dy][you.x + dx] == 0) {
        you.x += dx;
        you.y += dy;
    }
}

void game_loop() {
    int quit = 0;
    while (!quit) {
        draw_map();
        char c = getchar();
        switch (c) {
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
                quit = 1;
                break;
        }
    }
}

int main() {
    srand(time(NULL));
    generate_map();
    place_player();
    game_loop();
    return 0;
}