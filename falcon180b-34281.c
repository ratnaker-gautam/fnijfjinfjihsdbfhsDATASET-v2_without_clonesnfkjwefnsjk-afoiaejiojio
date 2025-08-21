//Falcon-180B DATASET v1.0 Category: Terminal Based Game ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25
#define PLAYER_X 1
#define PLAYER_Y 1
#define SPEED 2

char game_board[HEIGHT][WIDTH];
int player_x, player_y;

void init_game() {
    srand(time(NULL));
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            game_board[i][j] = rand() % 2? '.' : '#';
        }
    }
    player_x = PLAYER_X;
    player_y = PLAYER_Y;
    game_board[player_y][player_x] = '@';
}

void draw_game() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", game_board[i][j]);
        }
        printf("\n");
    }
}

int move_player(int dx, int dy) {
    int new_x = player_x + dx;
    int new_y = player_y + dy;

    if (game_board[new_y][new_x] == '.') {
        player_x = new_x;
        player_y = new_y;
        game_board[new_y][new_x] = '@';
        return 1;
    }

    return 0;
}

int main() {
    init_game();
    int running = 1;

    while (running) {
        draw_game();

        char input;
        scanf("%c", &input);

        switch (input) {
            case 'w':
                move_player(0, -1);
                break;
            case's':
                move_player(0, 1);
                break;
            case 'a':
                move_player(-1, 0);
                break;
            case 'd':
                move_player(1, 0);
                break;
            case 'q':
                running = 0;
                break;
            default:
                break;
        }

        usleep(100000);
    }

    return 0;
}