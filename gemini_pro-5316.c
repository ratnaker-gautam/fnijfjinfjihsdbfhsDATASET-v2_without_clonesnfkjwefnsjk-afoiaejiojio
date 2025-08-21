//GEMINI-pro DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25
#define MAX_ROOMS 10

typedef struct {
    int x, y, w, h;
} Rect;

typedef struct {
    Rect rect;
    char *name;
} Room;

typedef struct {
    int x, y;
} Point;

typedef struct {
    int x, y;
    int symbol;
} Entity;

char map[WIDTH][HEIGHT];
Room rooms[MAX_ROOMS];
int num_rooms = 0;
Entity player;

void generate_room(int x, int y, int w, int h) {
    for (int i = x; i < x + w; i++) {
        for (int j = y; j < y + h; j++) {
            map[i][j] = '.';
        }
    }
}

void generate_rooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        int w = rand() % 10 + 5;
        int h = rand() % 10 + 5;
        int x = rand() % (WIDTH - w);
        int y = rand() % (HEIGHT - h);
        Rect rect = {x, y, w, h};
        generate_room(x, y, w, h);
        rooms[num_rooms].rect = rect;
        rooms[num_rooms].name = NULL;
        num_rooms++;
    }
}

void generate_maze() {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            if (i == 0 || j == 0 || i == WIDTH - 1 || j == HEIGHT - 1) {
                map[i][j] = '#';
            } else {
                map[i][j] = '.';
            }
        }
    }

    for (int i = 0; i < num_rooms; i++) {
        Rect rect = rooms[i].rect;
        for (int j = rect.x; j < rect.x + rect.w; j++) {
            map[j][rect.y] = '.';
            map[j][rect.y + rect.h - 1] = '.';
        }
        for (int j = rect.y; j < rect.y + rect.h; j++) {
            map[rect.x][j] = '.';
            map[rect.x + rect.w - 1][j] = '.';
        }
    }
}

void print_map() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", map[j][i]);
        }
        printf("\n");
    }
}

void move_player(int dx, int dy) {
    player.x += dx;
    player.y += dy;
}

int main() {
    srand(time(NULL));

    generate_rooms();
    generate_maze();

    player.x = rooms[0].rect.x + 1;
    player.y = rooms[0].rect.y + 1;

    print_map();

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
                exit(0);
                break;
        }

        print_map();
    }

    return 0;
}