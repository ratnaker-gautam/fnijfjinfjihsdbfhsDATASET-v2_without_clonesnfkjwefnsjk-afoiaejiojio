//Code Llama-13B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 24
#define ROWS 4
#define COLUMNS 4

typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    Point pos;
    char symbol;
} Entity;

void draw_board(char board[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", board[i][j]);
        }
        printf("\n");
    }
}

void place_entities(Entity entities[], int num_entities, Point pos) {
    for (int i = 0; i < num_entities; i++) {
        entities[i].pos.x = pos.x + (i % ROWS) * 2;
        entities[i].pos.y = pos.y + (i / ROWS) * 2;
        entities[i].symbol = '0' + (i % 10);
    }
}

void move_entities(Entity entities[], int num_entities) {
    for (int i = 0; i < num_entities; i++) {
        int x = entities[i].pos.x;
        int y = entities[i].pos.y;
        int new_x = x + (rand() % 3 - 1);
        int new_y = y + (rand() % 3 - 1);
        if (new_x >= 0 && new_x < WIDTH && new_y >= 0 && new_y < HEIGHT) {
            entities[i].pos.x = new_x;
            entities[i].pos.y = new_y;
        }
    }
}

void draw_entities(Entity entities[], int num_entities, char board[HEIGHT][WIDTH]) {
    for (int i = 0; i < num_entities; i++) {
        board[entities[i].pos.y][entities[i].pos.x] = entities[i].symbol;
    }
}

int main() {
    srand(time(NULL));
    char board[HEIGHT][WIDTH] = {0};
    Entity entities[ROWS * COLUMNS];
    Point pos = {WIDTH / 2, HEIGHT / 2};
    place_entities(entities, ROWS * COLUMNS, pos);
    while (1) {
        draw_board(board);
        move_entities(entities, ROWS * COLUMNS);
        draw_entities(entities, ROWS * COLUMNS, board);
        printf("\n");
        sleep(1);
    }
    return 0;
}