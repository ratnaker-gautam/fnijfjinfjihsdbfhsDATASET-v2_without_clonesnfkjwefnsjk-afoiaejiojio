//GEMINI-pro DATASET v1.0 Category: Checkers Game ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#define SIZE 8
typedef struct {
    int x, y;
} point;
typedef struct {
    point p;
    int color;
} piece;
typedef struct {
    piece board[SIZE][SIZE];
    int turn;
} game;
void print_board(game *g) {
    int i, j;
    printf("  ");
    for (i = 0; i < SIZE; i++)
        printf("%d ", i);
    printf("\n");
    for (i = 0; i < SIZE; i++) {
        printf("%d ", i);
        for (j = 0; j < SIZE; j++) {
            if (g->board[i][j].color == 0)
                printf("  ");
            else if (g->board[i][j].color == 1)
                printf("■ ");
            else
                printf("● ");
        }
        printf("\n");
    }
}
int move_piece(game *g, point from, point to) {
    if (g->board[from.x][from.y].color == 0 || g->board[from.x][from.y].color == 3 - g->turn)
        return 0;
    if (abs(from.x - to.x) != abs(from.y - to.y))
        return 0;
    if (abs(from.x - to.x) != 1 && abs(from.x - to.x) != 2)
        return 0;
    if (g->board[to.x][to.y].color != 0)
        return 0;
    if (abs(from.x - to.x) == 2) {
        int x = (from.x + to.x) / 2;
        int y = (from.y + to.y) / 2;
        if (g->board[x][y].color != 3 - g->turn)
            return 0;
        g->board[x][y].color = 0;
    }
    g->board[to.x][to.y] = g->board[from.x][from.y];
    g->board[from.x][from.y].color = 0;
    if (to.x == (g->turn == 1 ? 0 : SIZE - 1)) {
        g->board[to.x][to.y].color = 3 - g->turn;
    }
    return 1;
}
int main() {
    game g;
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            g.board[i][j].color = 0;
        }
    }
    for (i = 0; i < 3; i++) {
        for (j = i % 2; j < SIZE; j += 2) {
            g.board[i][j].color = 1;
            g.board[SIZE - i - 1][j].color = 2;
        }
    }
    g.turn = 1;
    print_board(&g);
    while (1) {
        point from, to;
        printf("Enter the coordinates of the piece to move (x,y): ");
        scanf("%d %d", &from.x, &from.y);
        printf("Enter the coordinates of the destination (x,y): ");
        scanf("%d %d", &to.x, &to.y);
        if (move_piece(&g, from, to)) {
            print_board(&g);
            g.turn = 3 - g.turn;
        } else {
            printf("Invalid move.\n");
        }
    }
    return 0;
}