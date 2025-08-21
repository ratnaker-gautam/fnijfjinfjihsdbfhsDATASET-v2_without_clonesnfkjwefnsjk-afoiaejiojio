//Gemma-7B DATASET v1.0 Category: Checkers Game ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>

#define MAX_BOARD_SIZE 6

typedef struct Checker {
    int x;
    int y;
    int is_king;
} Checker;

Checker board[MAX_BOARD_SIZE][MAX_BOARD_SIZE];

void initialize_board() {
    for (int i = 0; i < MAX_BOARD_SIZE; i++) {
        for (int j = 0; j < MAX_BOARD_SIZE; j++) {
            board[i][j].x = -1;
            board[i][j].y = -1;
            board[i][j].is_king = 0;
        }
    }
}

void place_checker(int x, int y, Checker checker) {
    board[x][y] = checker;
}

Checker get_checker(int x, int y) {
    return board[x][y];
}

void move_checker(Checker checker, int dx, int dy) {
    checker.x += dx;
    checker.y += dy;
}

int main() {
    initialize_board();

    Checker checker1 = { 0, 0, 0 };
    Checker checker2 = { 5, 0, 0 };

    place_checker(checker1.x, checker1.y, checker1);
    place_checker(checker2.x, checker2.y, checker2);

    move_checker(checker1, 1, 1);
    move_checker(checker2, -1, 1);

    Checker moved_checker = get_checker(checker1.x, checker1.y);

    printf("Moved checker: x = %d, y = %d\n", moved_checker.x, moved_checker.y);

    return 0;
}