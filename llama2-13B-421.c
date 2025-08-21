//LLAMA2-13B DATASET v1.0 Category: Table Game ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define TABLE_WIDTH 10
#define TABLE_HEIGHT 6
#define PADDLE_WIDTH 3
#define PADDLE_HEIGHT 2
#define BALL_RADIUS 1.5

typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    Point top_left;
    Point bottom_right;
} Table;

Table table;

Point player_position[2];
int score[2] = {0, 0};

void init_table() {
    table.top_left.x = (TABLE_WIDTH / 2) - (PADDLE_WIDTH / 2);
    table.top_left.y = (TABLE_HEIGHT / 2) - (PADDLE_HEIGHT / 2);
    table.bottom_right.x = table.top_left.x + PADDLE_WIDTH;
    table.bottom_right.y = table.top_left.y + PADDLE_HEIGHT;
}

void update_position() {
    for (int i = 0; i < 2; i++) {
        if (score[i] == 0) {
            player_position[i].x = (rand() % (table.bottom_right.x - table.top_left.x)) + table.top_left.x;
            player_position[i].y = (rand() % (table.bottom_right.y - table.top_left.y)) + table.top_left.y;
        }
    }
}

void draw_table() {
    printf("   ");
    for (int i = 0; i < TABLE_WIDTH; i++) {
        printf("  ");
        for (int j = 0; j < TABLE_HEIGHT; j++) {
            if (i == table.top_left.x && j == table.top_left.y) {
                printf("O");
            } else if (i == table.bottom_right.x && j == table.bottom_right.y) {
                printf("O");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void draw_paddle() {
    for (int i = 0; i < 2; i++) {
        if (player_position[i].x >= table.top_left.x && player_position[i].x <= table.bottom_right.x &&
                player_position[i].y >= table.top_left.y && player_position[i].y <= table.bottom_right.y) {
            printf("P");
        }
    }
}

void update_ball() {
    int x = (rand() % (table.bottom_right.x - table.top_left.x)) + table.top_left.x;
    int y = (rand() % (table.bottom_right.y - table.top_left.y)) + table.top_left.y;
    if (x >= table.top_left.x && x <= table.bottom_right.x && y >= table.top_left.y && y <= table.bottom_right.y) {
        printf("B");
    }
}

int main() {
    init_table();
    update_position();
    draw_table();
    draw_paddle();
    update_ball();
    return 0;
}