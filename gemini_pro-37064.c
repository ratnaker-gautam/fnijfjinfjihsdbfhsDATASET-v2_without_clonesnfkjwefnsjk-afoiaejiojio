//GEMINI-pro DATASET v1.0 Category: Terminal Based Game ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

int map[HEIGHT][WIDTH];
int player_x, player_y;
int score;

void init_map() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            map[i][j] = 0;
        }
    }
}

void generate_maze() {
    srand(time(NULL));
    for (int i = 1; i < HEIGHT - 1; i++) {
        for (int j = 1; j < WIDTH - 1; j++) {
            if (rand() % 100 < 50) {
                map[i][j] = 1;
            }
        }
    }
}

void print_map() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == player_y && j == player_x) {
                printf("P");
            } else if (map[i][j] == 1) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void move_player(int dx, int dy) {
    if (map[player_y + dy][player_x + dx] == 0) {
        player_x += dx;
        player_y += dy;
        score++;
    }
}

int main() {
    init_map();
    generate_maze();
    player_x = 1;
    player_y = 1;
    score = 0;

    while (1) {
        print_map();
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
                return 0;
        }
    }

    return 0;
}