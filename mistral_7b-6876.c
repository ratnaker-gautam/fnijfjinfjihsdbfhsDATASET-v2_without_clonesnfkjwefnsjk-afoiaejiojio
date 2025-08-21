//MISTRAL-7B DATASET v1.0 Category: Bingo Simulator ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 5
#define BALLS_COUNT 30

typedef struct {
    int num;
    int is_called;
} number;

typedef struct {
    number board[BOARD_SIZE][BOARD_SIZE];
    int x, y;
} player;

void print_board(player *player) {
    int i, j;
    for (i = 0; i < BOARD_SIZE; i++) {
        for (j = 0; j < BOARD_SIZE; j++) {
            printf("%d%c", player->board[i][j].num, j == BOARD_SIZE - 1 ? '\n' : ' ');
            player->board[i][j].is_called ? printf(" X") : printf("   ");
        }
    }
    printf("\n");
}

void generate_balls(int *balls) {
    int i;
    srand(time(NULL));
    for (i = 0; i < BALLS_COUNT; i++) {
        balls[i] = rand() % 101 + 1;
    }
}

void mark_number(player *player, int number) {
    player->x = number / BOARD_SIZE;
    player->y = number % BOARD_SIZE;
    player->board[player->x][player->y].is_called = 1;
}

int check_bingo(player *player) {
    int i, j, row_bingo, col_bingo, diag1_bingo, diag2_bingo;

    for (i = 0; i < BOARD_SIZE; i++) {
        row_bingo = 1;
        for (j = 0; j < BOARD_SIZE; j++) {
            if (!player->board[i][j].is_called) {
                row_bingo = 0;
                break;
            }
        }
        if (row_bingo) {
            return 1;
        }

        col_bingo = 1;
        for (j = 0; j < BOARD_SIZE; j++) {
            if (!player->board[j][i].is_called) {
                col_bingo = 0;
                break;
            }
        }
        if (col_bingo) {
            return 1;
        }
    }

    diag1_bingo = 1;
    for (i = 0; i < BOARD_SIZE; i++) {
        if (!player->board[i][i].is_called) {
            diag1_bingo = 0;
            break;
        }
    }

    diag2_bingo = 1;
    for (i = 0; i < BOARD_SIZE; i++) {
        if (!player->board[i][BOARD_SIZE - 1 - i].is_called) {
            diag2_bingo = 0;
            break;
        }
    }

    return diag1_bingo || diag2_bingo;
}

int main() {
    player player;
    int balls[BALLS_COUNT];

    generate_balls(balls);

    printf("Your Bingo Card:\n");
    print_board(&player);

    int i;
    for (i = 0; i < BALLS_COUNT; i++) {
        printf("Ball %d: %d\n", i + 1, balls[i]);
        mark_number(&player, balls[i]);
        print_board(&player);
        if (check_bingo(&player)) {
            printf("Congratulations! You won!\n");
            break;
        }
    }

    if (i == BALLS_COUNT) {
        printf("Sorry, you lost this time.\n");
    }

    return 0;
}