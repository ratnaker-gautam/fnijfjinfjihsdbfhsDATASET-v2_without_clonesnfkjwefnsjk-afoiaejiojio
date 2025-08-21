//MISTRAL-7B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 21
#define HEIGHT 11
#define MAX_DEPTH 5
#define MAX_ROOMS 10
#define PLAYER_X 10
#define PLAYER_Y 10

typedef struct {
    int x, y;
} position;

char level[HEIGHT][WIDTH];
position player, rooms[MAX_ROOMS], monsters[10];
int depth = 0, room_count = 0, gold = 0, potions = 0;

void init_level() {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            level[i][j] = '#';
        }
        level[i][WIDTH - 2] = ' '; // leave an exit space
    }

    level[HEIGHT - 1][WIDTH - 2] = 'E'; // set exit
}

void generate_room(int x, int y, int size) {
    int i, j;

    for (i = x; i < x + size; i++) {
        for (j = y; j < y + size; j++) {
            if (i < 0 || i >= WIDTH || j < 0 || j >= HEIGHT) continue;
            level[j][i] = '.' ; // empty space
            if (i == x && j == y) level[j][i] = 'S'; // set room start
        }
    }
}

void spawn_monster() {
    int i, j;

    do {
        do {
            monsters[room_count].x = rand() % WIDTH;
            monsters[room_count].y = rand() % HEIGHT;
        } while (level[monsters[room_count].y][monsters[room_count].x] != '#');

        level[monsters[room_count].y][monsters[room_count].x] = 'M';
        room_count++;
    } while (room_count < 10);
}

void generate_level() {
    int i, j, x, y, room_size;

    srand(time(NULL));

    init_level();

    generate_room(WIDTH / 2, HEIGHT / 2, 3); // generate player's room
    player.x = PLAYER_X;
    player.y = PLAYER_Y;

    for (i = 0; i < depth && room_count < MAX_ROOMS; i++) {
        do {
            x = rand() % (WIDTH / 2);
            y = rand() % (HEIGHT / 2);
        } while (level[y][x] != '#');

        room_size = 1 + rand() % 4;
        generate_room(x, y, room_size);
        rooms[depth++] = (position){ x, y };
    }

    spawn_monster();
}

void print_level() {
    int i, j;

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            putchar(level[i][j]);
        }
        putchar('\n');
    }
}

int main() {
    generate_level();
    print_level();

    while (1) {
        // Add your game logic here
    }

    return 0;
}