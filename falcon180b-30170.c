//Falcon-180B DATASET v1.0 Category: Game ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 10
#define WIDTH 20
#define NUM_MINES 10

char board[HEIGHT][WIDTH];
int num_mines_left;

void init_board() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            board[i][j] = '.';
        }
    }
}

void place_mines() {
    for (int i = 0; i < NUM_MINES; i++) {
        int x, y;
        do {
            x = rand() % HEIGHT;
            y = rand() % WIDTH;
        } while (board[x][y] == '*');

        board[x][y] = '*';
    }
}

void print_board() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", board[i][j]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    init_board();
    place_mines();
    int player_x = 0, player_y = 0;

    while (1) {
        system("clear");
        print_board();
        printf("Player at (%d,%d)\n", player_x, player_y);

        char move;
        scanf("%c", &move);

        switch (move) {
            case 'w':
                if (player_y > 0 && board[player_y - 1][player_x]!= '*') {
                    player_y--;
                }
                break;
            case's':
                if (player_y < HEIGHT - 1 && board[player_y + 1][player_x]!= '*') {
                    player_y++;
                }
                break;
            case 'a':
                if (player_x > 0 && board[player_y][player_x - 1]!= '*') {
                    player_x--;
                }
                break;
            case 'd':
                if (player_x < WIDTH - 1 && board[player_y][player_x + 1]!= '*') {
                    player_x++;
                }
                break;
            default:
                continue;
        }

        if (board[player_y][player_x] == '*') {
            printf("You hit a mine! Game over.\n");
            return 1;
        } else if (board[player_y][player_x] == 'E') {
            printf("You reached the end! Congratulations!\n");
            return 0;
        }
    }

    return 0;
}