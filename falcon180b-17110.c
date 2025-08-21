//Falcon-180B DATASET v1.0 Category: Game ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 10
#define NUM_MINES 10

typedef struct {
    int x;
    int y;
} Point;

void init_board(char board[BOARD_SIZE][BOARD_SIZE]) {
    for (int i = 0; i < BOARD_SIZE; ++i) {
        for (int j = 0; j < BOARD_SIZE; ++j) {
            board[i][j] = '.';
        }
    }
}

void place_mines(char board[BOARD_SIZE][BOARD_SIZE]) {
    for (int i = 0; i < NUM_MINES; ++i) {
        Point mine;
        do {
            mine.x = rand() % BOARD_SIZE;
            mine.y = rand() % BOARD_SIZE;
        } while (board[mine.x][mine.y] == '*');

        board[mine.x][mine.y] = '*';
    }
}

int count_adjacent_mines(char board[BOARD_SIZE][BOARD_SIZE], Point p) {
    int count = 0;
    for (int i = -1; i <= 1; ++i) {
        for (int j = -1; j <= 1; ++j) {
            if ((i == 0 && j == 0) || count >= 8) break;

            Point q = {p.x + i, p.y + j};
            if (q.x >= 0 && q.x < BOARD_SIZE && q.y >= 0 && q.y < BOARD_SIZE &&
                board[q.x][q.y] == '*') {
                ++count;
            }
        }
    }
    return count;
}

void print_board(char board[BOARD_SIZE][BOARD_SIZE]) {
    for (int i = 0; i < BOARD_SIZE; ++i) {
        for (int j = 0; j < BOARD_SIZE; ++j) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    char board[BOARD_SIZE][BOARD_SIZE];
    init_board(board);
    place_mines(board);

    int num_revealed = 0;
    while (num_revealed < BOARD_SIZE * BOARD_SIZE) {
        int x, y;
        do {
            x = rand() % BOARD_SIZE;
            y = rand() % BOARD_SIZE;
        } while (board[x][y]!= '*' && board[x][y]!= '.');

        if (board[x][y] == '*') {
            board[x][y] = 'X';
            ++num_revealed;
        } else {
            board[x][y] = '.';
        }

        print_board(board);
        printf("Revealed tiles: %d\n", num_revealed);
        printf("Remaining mines: %d\n", BOARD_SIZE * BOARD_SIZE - num_revealed);
    }

    return 0;
}