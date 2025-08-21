//GEMINI-pro DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: mathematical
#include <stdlib.h>
#include <time.h>
#include <stdio.h>
#include <math.h>

#define WIDTH  80
#define HEIGHT 25

typedef struct {
    int x, y;
} Point;

typedef struct {
    char symbol;
    int color;
} Tile;

typedef struct {
    Point position;
    int hp;
    int atk;
    int def;
} Player;

Tile map[HEIGHT][WIDTH];
Player player = { {WIDTH / 2, HEIGHT / 2}, 100, 10, 5 };

void generate_map() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            map[y][x].symbol = '.';
            map[y][x].color = 0;
        }
    }

    int num_rooms = 10;
    for (int i = 0; i < num_rooms; i++) {
        int rx = rand() % (WIDTH - 10) + 5;
        int ry = rand() % (HEIGHT - 10) + 5;
        int rw = rand() % 10 + 5;
        int rh = rand() % 10 + 5;
        for (int y = 0; y < rh; y++) {
            for (int x = 0; x < rw; x++) {
                map[ry + y][rx + x].symbol = ' ';
                map[ry + y][rx + x].color = 2;
            }
        }
    }

    int num_corridors = 10;
    for (int i = 0; i < num_corridors; i++) {
        int sx = rand() % (WIDTH - 10) + 5;
        int sy = rand() % (HEIGHT - 10) + 5;
        int dx = rand() % (WIDTH - 10) + 5;
        int dy = rand() % (HEIGHT - 10) + 5;
        int x = sx, y = sy;
        while (x != dx || y != dy) {
            if (dx > sx) {
                x++;
            } else if (dx < sx) {
                x--;
            }
            if (dy > sy) {
                y++;
            } else if (dy < sy) {
                y--;
            }
            map[y][x].symbol = ' ';
            map[y][x].color = 2;
        }
    }
}

void draw_map() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf("%c", map[y][x].symbol);
        }
        printf("\n");
    }
}

void move_player(int dx, int dy) {
    if (map[player.position.y + dy][player.position.x + dx].symbol != '#') {
        player.position.x += dx;
        player.position.y += dy;
    }
}

int main() {
    srand(time(NULL));

    generate_map();

    while (1) {
        draw_map();

        int ch = getchar();
        switch (ch) {
            case 'w':
                move_player(0, -1);
                break;
            case 's':
                move_player(0, 1);
                break;
            case 'a':
                move_player(-1, 0);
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