//Code Llama-13B DATASET v1.0 Category: Checkers Game ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CHECKERS 16

typedef struct {
    int x, y;
} Position;

typedef struct {
    Position position;
    int color;
} Checker;

void print_board(Checker board[MAX_CHECKERS]) {
    int i, j;
    for (i = 0; i < 8; i++) {
        for (j = 0; j < 8; j++) {
            if (board[i * 8 + j].color == 1) {
                printf("X ");
            } else if (board[i * 8 + j].color == 2) {
                printf("O ");
            } else {
                printf(". ");
            }
        }
        printf("\n");
    }
}

void move_checker(Checker board[MAX_CHECKERS], int from, int to) {
    Checker checker = board[from];
    board[from].color = 0;
    board[to].color = checker.color;
    board[to].position = checker.position;
}

int main() {
    Checker board[MAX_CHECKERS];
    int i, j, k;
    srand(time(NULL));
    for (i = 0; i < MAX_CHECKERS; i++) {
        board[i].position.x = i % 8;
        board[i].position.y = i / 8;
        board[i].color = (rand() % 2) + 1;
    }
    print_board(board);
    while (1) {
        int from, to;
        printf("Enter the position of the checker you want to move (e.g. 2,4): ");
        scanf("%d,%d", &from, &to);
        move_checker(board, from, to);
        print_board(board);
        printf("Press enter to continue...");
        getchar();
    }
    return 0;
}