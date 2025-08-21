//Falcon-180B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 30
#define MAX_ROOMS 50
#define MAX_MONSTERS 10

typedef struct {
    int x, y;
} Point;

typedef struct {
    char c;
    int color;
} Cell;

typedef struct {
    Point pos;
    char symbol;
    int color;
} Entity;

Cell map[HEIGHT][WIDTH];
Entity player;
Entity monsters[MAX_MONSTERS];
int num_monsters;

void init_map() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            map[i][j].c = '.';
            map[i][j].color = 0;
        }
    }
}

void generate_dungeon() {
    int rooms_generated = 0;

    while (rooms_generated < MAX_ROOMS) {
        int x, y, w, h;
        do {
            x = rand() % HEIGHT;
            y = rand() % WIDTH;
            w = rand() % (WIDTH - x) + 1;
            h = rand() % (HEIGHT - y) + 1;
        } while (w < 2 || h < 2);

        for (int i = x; i < x + w; i++) {
            for (int j = y; j < y + h; j++) {
                map[i][j].c = '#';
                map[i][j].color = 1;
            }
        }

        rooms_generated++;
    }

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (map[i][j].c == '.') {
                map[i][j].color = 2;
            }
        }
    }
}

void generate_entities() {
    player.pos.x = rand() % HEIGHT;
    player.pos.y = rand() % WIDTH;
    player.symbol = '@';
    player.color = 3;

    num_monsters = rand() % MAX_MONSTERS + 1;

    for (int i = 0; i < num_monsters; i++) {
        monsters[i].pos.x = rand() % HEIGHT;
        monsters[i].pos.y = rand() % WIDTH;
        monsters[i].symbol = 'o';
        monsters[i].color = 4;
    }
}

void draw_map() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", map[i][j].c);
        }
        printf("\n");
    }
}

int main() {
    srand(time(0));

    init_map();
    generate_dungeon();
    generate_entities();

    while (1) {
        draw_map();
        getchar();

        for (int i = 0; i < num_monsters; i++) {
            if (monsters[i].pos.x == player.pos.x && monsters[i].pos.y == player.pos.y) {
                printf("You have been killed by a monster!\n");
                return 1;
            }
        }
    }

    return 0;
}