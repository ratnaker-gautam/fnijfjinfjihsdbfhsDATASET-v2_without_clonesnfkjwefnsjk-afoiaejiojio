//MISTRAL-7B DATASET v1.0 Category: Terminal Based Game ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 5
#define COLS 5

typedef struct {
    int value;
    int is_visited;
} cell;

cell board[ROWS][COLS];

int rand_num() {
    return rand() % 10;
}

void print_board(void) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%d ", board[i][j].value);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j].value = rand_num();
            board[i][j].is_visited = 0;
        }
    }

    int x = 0, y = 0;
    print_board();

    while (1) {
        if (x < 0 || x >= ROWS || y < 0 || y >= COLS) {
            printf("You are out of the board!\n");
            break;
        }
        if (board[x][y].is_visited) {
            printf("You have already visited this cell!\n");
            break;
        }
        printf("You are at cell (%d, %d) with value %d.\n", x, y, board[x][y].value);
        board[x][y].is_visited = 1;

        int dx[] = {1, 0, -1, 0};
        int dy[] = {0, 1, 0, -1};

        for (int i = 0; i < 4; i++) {
            int nx = x + dx[i];
            int ny = y + dy[i];

            if (nx >= 0 && nx < ROWS && ny >= 0 && ny < COLS && board[nx][ny].value > board[x][y].value) {
                x = nx;
                y = ny;
                print_board();
                break;
            }
        }
    }

    return 0;
}