//Falcon-180B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25
#define START_X 0
#define START_Y 0

typedef struct {
    int x, y;
} Point;

void generate_map(char map[HEIGHT][WIDTH]);
void print_map(const char map[HEIGHT][WIDTH]);
int is_valid_move(const char map[HEIGHT][WIDTH], int x, int y);
void move_player(char map[HEIGHT][WIDTH], int *x, int *y, int dx, int dy);

int main() {
    srand(time(NULL));

    char map[HEIGHT][WIDTH];
    generate_map(map);

    int player_x = START_X;
    int player_y = START_Y;

    while (1) {
        system("clear");
        print_map(map);

        char key = getchar();

        if (key == 'q') {
            break;
        } else if (key == 'w' && is_valid_move(map, player_x, player_y - 1)) {
            move_player(map, &player_x, &player_y, 0, -1);
        } else if (key =='s' && is_valid_move(map, player_x, player_y + 1)) {
            move_player(map, &player_x, &player_y, 0, 1);
        } else if (key == 'a' && is_valid_move(map, player_x - 1, player_y)) {
            move_player(map, &player_x, &player_y, -1, 0);
        } else if (key == 'd' && is_valid_move(map, player_x + 1, player_y)) {
            move_player(map, &player_x, &player_y, 1, 0);
        }
    }

    return 0;
}

void generate_map(char map[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            map[i][j] = rand() % 2? '#' : '.';
        }
    }

    // Set start position
    map[START_Y][START_X] = '@';
}

void print_map(const char map[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            printf("%c", map[i][j]);
        }
        printf("\n");
    }
}

int is_valid_move(const char map[HEIGHT][WIDTH], int x, int y) {
    return x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT && map[y][x] == '.';
}

void move_player(char map[HEIGHT][WIDTH], int *x, int *y, int dx, int dy) {
    (*x) += dx;
    (*y) += dy;

    if (!is_valid_move(map, *x, *y)) {
        (*x) -= dx;
        (*y) -= dy;
    }

    map[*y][*x] = '@';
}