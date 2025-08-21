//GEMINI-pro DATASET v1.0 Category: Procedural Space Adventure ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define WIDTH 80
#define HEIGHT 25

char map[HEIGHT][WIDTH];
int player_x, player_y;
int game_over = 0;

void generate_map() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (rand() % 10 == 0) {
                map[y][x] = '#';
            } else {
                map[y][x] = '.';
            }
        }
    }
}

void place_player() {
    player_x = rand() % WIDTH;
    player_y = rand() % HEIGHT;
}

void draw_map() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x == player_x && y == player_y) {
                printf("@");
            } else {
                printf("%c", map[y][x]);
            }
        }
        printf("\n");
    }
}

void move_player(int dx, int dy) {
    int new_x = player_x + dx;
    int new_y = player_y + dy;

    if (new_x < 0 || new_x >= WIDTH || new_y < 0 || new_y >= HEIGHT) {
        return;
    }

    if (map[new_y][new_x] == '#') {
        game_over = 1;
        return;
    }

    player_x = new_x;
    player_y = new_y;
}

int main() {
    srand(time(NULL));

    generate_map();
    place_player();

    while (!game_over) {
        draw_map();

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
        }
    }

    printf("Game over!\n");
    return 0;
}