//Falcon-180B DATASET v1.0 Category: Terminal Based Game ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25
#define BOARD_WIDTH 10
#define BOARD_HEIGHT 10
#define NUM_ENEMIES 10

char board[BOARD_HEIGHT][BOARD_WIDTH];
char player = '@';
char enemy = 'E';
int player_x = 0;
int player_y = 0;
int score = 0;
int num_enemies_left = NUM_ENEMIES;

void init_board() {
    for (int i = 0; i < BOARD_HEIGHT; i++) {
        for (int j = 0; j < BOARD_WIDTH; j++) {
            board[i][j] = '.';
        }
    }
}

void draw_board() {
    for (int i = 0; i < BOARD_HEIGHT; i++) {
        for (int j = 0; j < BOARD_WIDTH; j++) {
            printf("%c", board[i][j]);
        }
        printf("\n");
    }
}

void move_player(int dx, int dy) {
    char next_x = player_x + dx;
    char next_y = player_y + dy;

    if (next_x >= 0 && next_x < BOARD_WIDTH && next_y >= 0 && next_y < BOARD_HEIGHT && board[next_y][next_x] == '.') {
        player_x = next_x;
        player_y = next_y;
        board[player_y][player_x] = player;
    }
}

void generate_enemies() {
    srand(time(NULL));
    for (int i = 0; i < num_enemies_left; i++) {
        int x = rand() % BOARD_WIDTH;
        int y = rand() % BOARD_HEIGHT;

        if (board[y][x] == '.') {
            board[y][x] = enemy;
            num_enemies_left--;
        }
    }
}

void game_over() {
    printf("Game Over! Your score is: %d\n", score);
    exit(0);
}

int main() {
    init_board();
    int running = 1;
    while (running) {
        draw_board();
        printf("Score: %d\n", score);

        char input;
        scanf("%c", &input);

        switch (input) {
            case 'w':
                move_player(0, -1);
                break;
            case 'a':
                move_player(-1, 0);
                break;
            case's':
                move_player(0, 1);
                break;
            case 'd':
                move_player(1, 0);
                break;
            default:
                break;
        }

        if (player_x == BOARD_WIDTH - 1 && player_y == BOARD_HEIGHT - 1) {
            game_over();
        }

        generate_enemies();
    }

    return 0;
}