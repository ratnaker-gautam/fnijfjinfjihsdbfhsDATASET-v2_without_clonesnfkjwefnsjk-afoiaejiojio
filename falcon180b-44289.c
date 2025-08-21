//Falcon-180B DATASET v1.0 Category: Terminal Based Game ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 50
#define BOARD_SIZE (HEIGHT * WIDTH)

#define EMPTY '.'
#define WALL '#'
#define PLAYER '@'
#define ENEMY 'X'
#define TREASURE '$'

char board[BOARD_SIZE];
int player_x, player_y;
int enemy_x, enemy_y;
int treasure_x, treasure_y;

void generate_board() {
    for (int i = 0; i < BOARD_SIZE; ++i) {
        board[i] = WALL;
    }
    player_x = rand() % HEIGHT;
    player_y = rand() % WIDTH;
    board[player_y * HEIGHT + player_x] = PLAYER;
    enemy_x = rand() % HEIGHT;
    enemy_y = rand() % WIDTH;
    board[enemy_y * HEIGHT + enemy_x] = ENEMY;
    treasure_x = rand() % HEIGHT;
    treasure_y = rand() % WIDTH;
    board[treasure_y * HEIGHT + treasure_x] = TREASURE;
}

void print_board() {
    for (int i = 0; i < BOARD_SIZE; ++i) {
        printf("%c", board[i]);
    }
    printf("\n");
}

int main() {
    srand(time(0));
    generate_board();

    while (1) {
        system("clear");
        print_board();

        char move;
        scanf("%c", &move);

        int new_x = player_x;
        int new_y = player_y;

        switch (move) {
            case 'w':
                --new_y;
                break;
            case 'a':
                --new_x;
                break;
            case's':
                ++new_y;
                break;
            case 'd':
                ++new_x;
                break;
            default:
                continue;
        }

        if (new_x >= 0 && new_x < HEIGHT && new_y >= 0 && new_y < WIDTH &&
            board[new_y * HEIGHT + new_x] == EMPTY) {
            player_x = new_x;
            player_y = new_y;
            board[player_y * HEIGHT + player_x] = PLAYER;
        }
    }

    return 0;
}