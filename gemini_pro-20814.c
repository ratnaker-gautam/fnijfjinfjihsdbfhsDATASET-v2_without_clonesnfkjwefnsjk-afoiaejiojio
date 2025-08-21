//GEMINI-pro DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: creative
#include <stdlib.h>
#include <time.h>
#include <stdio.h>
#include <string.h>

#define WIDTH 80
#define HEIGHT 25

char map[HEIGHT][WIDTH];

typedef struct {
    int x, y;
} Position;

typedef struct {
    char *name;
    int hp;
    int atk;
    int def;
    Position pos;
} Entity;

Entity player;

void generate_map() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            map[y][x] = '.';
        }
    }

    for (int i = 0; i < 10; i++) {
        int x = rand() % WIDTH;
        int y = rand() % HEIGHT;
        map[y][x] = '#';
    }
}

void generate_player() {
    player.name = "Player";
    player.hp = 100;
    player.atk = 10;
    player.def = 5;
    player.pos.x = WIDTH / 2;
    player.pos.y = HEIGHT / 2;
}

void move_player(int dx, int dy) {
    player.pos.x += dx;
    player.pos.y += dy;

    if (map[player.pos.y][player.pos.x] == '#') {
        player.pos.x -= dx;
        player.pos.y -= dy;
    }
}

void display() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (player.pos.x == x && player.pos.y == y) {
                printf("@");
            } else {
                printf("%c", map[y][x]);
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    generate_map();
    generate_player();

    while (1) {
        display();

        char input;
        scanf(" %c", &input);

        switch (input) {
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