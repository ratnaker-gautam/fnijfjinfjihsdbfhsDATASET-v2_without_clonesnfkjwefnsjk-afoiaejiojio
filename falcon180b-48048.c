//Falcon-180B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: complex
#include <stdlib.h>
#include <stdio.h>
#include <time.h>
#include <string.h>

#define ROWS 10
#define COLS 10
#define NUM_ROOMS 10
#define NUM_MONSTERS 10
#define NUM_ITEMS 10

char map[ROWS][COLS];
int player_pos_x, player_pos_y;
int num_rooms = 0;
int num_monsters = 0;
int num_items = 0;

void generate_map() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            map[i][j] = rand() % 2 == 0? '.' : '#';
        }
    }
    player_pos_x = 0;
    player_pos_y = 0;
}

void generate_rooms() {
    int i;
    for (i = 0; i < NUM_ROOMS; i++) {
        int x = rand() % ROWS;
        int y = rand() % COLS;
        int w = rand() % 5 + 2;
        int h = rand() % 5 + 2;
        if (x + w > ROWS) {
            w = ROWS - x - 1;
        }
        if (y + h > COLS) {
            h = COLS - y - 1;
        }
        int room_num = num_rooms++;
        map[x][y] = 'R' + room_num;
        map[x + w - 1][y + h - 1] = 'R' + room_num;
    }
}

void generate_monsters() {
    int i;
    for (i = 0; i < NUM_MONSTERS; i++) {
        int x = rand() % ROWS;
        int y = rand() % COLS;
        map[x][y] = 'M';
    }
}

void generate_items() {
    int i;
    for (i = 0; i < NUM_ITEMS; i++) {
        int x = rand() % ROWS;
        int y = rand() % COLS;
        map[x][y] = 'I';
    }
}

int main() {
    srand(time(NULL));
    generate_map();
    generate_rooms();
    generate_monsters();
    generate_items();
    return 0;
}