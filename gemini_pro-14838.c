//GEMINI-pro DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

char map[HEIGHT][WIDTH];

typedef struct {
    int x;
    int y;
    int hp;
    int atk;
    int def;
} Player;

Player player;

void generate_map() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (rand() % 100 < 50) {
                map[i][j] = '#';
            } else {
                map[i][j] = '.';
            }
        }
    }
}

void place_player() {
    player.x = rand() % WIDTH;
    player.y = rand() % HEIGHT;
}

void draw_map() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (player.x == j && player.y == i) {
                printf("@");
            } else {
                printf("%c", map[i][j]);
            }
        }
        printf("\n");
    }
}

void move_player(int dx, int dy) {
    if (map[player.y + dy][player.x + dx] == '.') {
        player.x += dx;
        player.y += dy;
    }
}

int main() {
    srand(time(NULL));
    generate_map();
    place_player();
    while (1) {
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
                return 0;
        }
    }
    return 0;
}