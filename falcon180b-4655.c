//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 24

char map[HEIGHT][WIDTH];
int player_x = 0, player_y = 0;
int score = 0;

void init_map() {
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            map[i][j] = rand() % 2? '.' : '#';
        }
    }
    map[0][0] = '.';
    map[HEIGHT - 1][WIDTH - 1] = '.';
}

void print_map() {
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            printf("%c", map[i][j]);
        }
        printf("\n");
    }
}

void move_player(int dx, int dy) {
    int nx = player_x + dx, ny = player_y + dy;
    if (map[ny][nx] == '.') {
        player_x = nx;
        player_y = ny;
    }
}

int main() {
    srand(time(NULL));
    init_map();
    print_map();

    while (1) {
        char key;
        if (scanf(" %c", &key)!= 1) {
            break;
        }
        switch (key) {
            case 'w':
            case 'W':
                move_player(0, -1);
                break;
            case's':
            case 'S':
                move_player(0, 1);
                break;
            case 'a':
            case 'A':
                move_player(-1, 0);
                break;
            case 'd':
            case 'D':
                move_player(1, 0);
                break;
            default:
                continue;
        }
        print_map();
        if (map[player_y][player_x] == '*') {
            score++;
            init_map();
            print_map();
        }
    }

    return 0;
}