//Falcon-180B DATASET v1.0 Category: Terminal Based Game ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 10
#define NUM_MINES 10

int board[BOARD_SIZE][BOARD_SIZE];
int num_mines_remaining;

void init_board() {
    int i, j;
    for (i = 0; i < BOARD_SIZE; i++) {
        for (j = 0; j < BOARD_SIZE; j++) {
            board[i][j] = 0;
        }
    }

    int count = 0;
    while (count < NUM_MINES) {
        int x, y;
        do {
            x = rand() % BOARD_SIZE;
            y = rand() % BOARD_SIZE;
        } while (board[x][y] == 1);

        board[x][y] = -1;
        count++;
    }

    num_mines_remaining = NUM_MINES;
}

void print_board() {
    int i, j;
    for (i = 0; i < BOARD_SIZE; i++) {
        for (j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == -1) {
                printf("*");
            } else if (board[i][j] == 1) {
                printf("X");
            } else {
                printf("%d", board[i][j]);
            }
        }
        printf("\n");
    }
}

int check_win() {
    int i, j;
    for (i = 0; i < BOARD_SIZE; i++) {
        for (j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == 0) {
                return 0;
            }
        }
    }
    return 1;
}

int main() {
    srand(time(NULL));
    init_board();
    print_board();

    int x, y;
    int game_over = 0;

    while (!game_over) {
        printf("Enter coordinates: ");
        scanf("%d%d", &x, &y);

        if (board[x][y] == -1) {
            printf("You hit a mine! Game over.\n");
            game_over = 1;
        } else if (board[x][y] == 0) {
            int count = 0;
            if (x > 0 && board[x - 1][y] == -1) {
                count++;
            }
            if (x < BOARD_SIZE - 1 && board[x + 1][y] == -1) {
                count++;
            }
            if (y > 0 && board[x][y - 1] == -1) {
                count++;
            }
            if (y < BOARD_SIZE - 1 && board[x][y + 1] == -1) {
                count++;
            }

            if (count == 0) {
                board[x][y] = 1;
            } else {
                board[x][y] = count;
            }
        } else {
            printf("You already checked this spot.\n");
        }

        if (check_win()) {
            printf("Congratulations! You won!\n");
            game_over = 1;
        }

        print_board();
    }

    return 0;
}