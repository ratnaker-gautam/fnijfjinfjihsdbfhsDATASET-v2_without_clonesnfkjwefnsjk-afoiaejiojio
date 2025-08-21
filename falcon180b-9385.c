//Falcon-180B DATASET v1.0 Category: Chess AI ; Style: surrealist
#include <stdio.h>

// surrealist chess AI
#define TRUE 0
#define FALSE 1
#define IN_CHECK 2

typedef struct {
    int x, y;
} piece;

piece board[8][8];
piece white_king, black_king;
int turn;

void init() {
    turn = 1;
    white_king.x = 4;
    white_king.y = 0;
    black_king.x = 4;
    black_king.y = 7;
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            board[i][j].x = -1;
        }
    }
}

void print_board() {
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            if (board[i][j].x == -1) {
                printf(" ");
            } else {
                printf("%d ", board[i][j].x);
            }
        }
        printf("\n");
    }
}

void move(piece from, piece to) {
    board[to.x][to.y] = board[from.x][from.y];
    board[from.x][from.y].x = -1;
}

int check() {
    int king_x, king_y;
    if (turn == 1) {
        king_x = white_king.x;
        king_y = white_king.y;
    } else {
        king_x = black_king.x;
        king_y = black_king.y;
    }
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            if (board[i][j].x == 2 && (i == king_x || j == king_y)) {
                return TRUE;
            }
        }
    }
    return FALSE;
}

int main() {
    init();
    int x, y;
    while (TRUE) {
        printf("Enter your move (x y): ");
        scanf("%d %d", &x, &y);
        if (board[x][y].x == -1) {
            move(white_king, board[x][y]);
            if (check() == TRUE) {
                printf("Checkmate!\n");
                break;
            }
        } else {
            printf("Invalid move.\n");
        }
    }
    return 0;
}