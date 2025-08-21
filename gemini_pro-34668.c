//GEMINI-pro DATASET v1.0 Category: Checkers Game ; Style: accurate
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 8

typedef struct {
    int x;
    int y;
} Position;

typedef struct {
    Position position;
    int color; // 0 for black, 1 for white
    int king; // 0 for not king, 1 for king
} Piece;

typedef struct {
    Piece board[BOARD_SIZE][BOARD_SIZE];
} Board;

void initialize_board(Board *board) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board->board[i][j].position.x = i;
            board->board[i][j].position.y = j;
            board->board[i][j].color = -1;
            board->board[i][j].king = 0;
        }
    }

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if ((i + j) % 2 == 0) {
                board->board[i][j].color = 0;
            }
        }
    }

    for (int i = BOARD_SIZE - 3; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if ((i + j) % 2 == 0) {
                board->board[i][j].color = 1;
            }
        }
    }
}

void print_board(Board *board) {
    printf("  ");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", i);
    }
    printf("\n");

    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", i);
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board->board[i][j].color == -1) {
                printf("  ");
            } else if (board->board[i][j].color == 0) {
                printf("B ");
            } else if (board->board[i][j].color == 1) {
                printf("W ");
            }
        }
        printf("\n");
    }
}

int is_valid_move(Board *board, Position *from, Position *to) {
    if (from->x < 0 || from->x >= BOARD_SIZE || from->y < 0 || from->y >= BOARD_SIZE) {
        return 0;
    }
    if (to->x < 0 || to->x >= BOARD_SIZE || to->y < 0 || to->y >= BOARD_SIZE) {
        return 0;
    }
    if (board->board[from->x][from->y].color == -1) {
        return 0;
    }
    if (board->board[to->x][to->y].color != -1) {
        return 0;
    }
    if (board->board[from->x][from->y].color == board->board[to->x][to->y].color) {
        return 0;
    }
    if (board->board[from->x][from->y].king == 1) {
        return 1;
    }
    if (board->board[from->x][from->y].color == 0) {
        if (to->x <= from->x) {
            return 0;
        }
    } else if (board->board[from->x][from->y].color == 1) {
        if (to->x >= from->x) {
            return 0;
        }
    }
    return 1;
}

int make_move(Board *board, Position *from, Position *to) {
    if (!is_valid_move(board, from, to)) {
        return 0;
    }

    board->board[to->x][to->y] = board->board[from->x][from->y];
    board->board[from->x][from->y].color = -1;

    if (to->x == 0 || to->x == BOARD_SIZE - 1) {
        board->board[to->x][to->y].king = 1;
    }

    return 1;
}

int main() {
    Board board;
    initialize_board(&board);

    while (1) {
        print_board(&board);

        Position from, to;
        printf("Enter the coordinates of the piece you want to move (from): ");
        scanf("%d %d", &from.x, &from.y);
        printf("Enter the coordinates of the position you want to move to (to): ");
        scanf("%d %d", &to.x, &to.y);

        if (!make_move(&board, &from, &to)) {
            printf("Invalid move!\n");
        }
    }

    return 0;
}