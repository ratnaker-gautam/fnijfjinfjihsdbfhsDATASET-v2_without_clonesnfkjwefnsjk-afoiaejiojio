//Falcon-180B DATASET v1.0 Category: Terminal Based Game ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25
#define BOARD_SIZE (WIDTH * HEIGHT)

void init_board(char board[BOARD_SIZE]) {
    for (int i = 0; i < BOARD_SIZE; ++i) {
        board[i] = '.';
    }
}

void print_board(const char board[BOARD_SIZE]) {
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            printf("%c", board[i * WIDTH + j]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    char board[BOARD_SIZE];
    init_board(board);

    int player_x = 0;
    int player_y = 0;

    while (1) {
        system("clear");
        print_board(board);

        if (player_x == 0 && player_y == 0) {
            player_x = rand() % WIDTH;
            player_y = rand() % HEIGHT;
            board[player_y * WIDTH + player_x] = 'P';
        }

        char move;
        scanf("%c", &move);

        switch (move) {
            case 'w':
                if (player_y > 0 && board[player_y - 1 * WIDTH + player_x] == '.' &&
                    player_y - 1 < HEIGHT) {
                    player_y--;
                    board[player_y * WIDTH + player_x] = 'P';
                    board[player_y - 1 * WIDTH + player_x] = '.';
                }
                break;
            case's':
                if (player_y < HEIGHT - 1 && board[player_y + 1 * WIDTH + player_x] == '.' &&
                    player_y + 1 < HEIGHT) {
                    player_y++;
                    board[player_y * WIDTH + player_x] = 'P';
                    board[player_y + 1 * WIDTH + player_x] = '.';
                }
                break;
            case 'a':
                if (player_x > 0 && board[player_y * WIDTH + player_x - 1] == '.' &&
                    player_x - 1 < WIDTH) {
                    player_x--;
                    board[player_y * WIDTH + player_x] = 'P';
                    board[player_y * WIDTH + player_x - 1] = '.';
                }
                break;
            case 'd':
                if (player_x < WIDTH - 1 && board[player_y * WIDTH + player_x + 1] == '.' &&
                    player_x + 1 < WIDTH) {
                    player_x++;
                    board[player_y * WIDTH + player_x] = 'P';
                    board[player_y * WIDTH + player_x + 1] = '.';
                }
                break;
            default:
                break;
        }

        if (board[player_y * WIDTH + player_x] == 'E') {
            printf("You won!\n");
            break;
        }
    }

    return 0;
}