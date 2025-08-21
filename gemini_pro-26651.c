//GEMINI-pro DATASET v1.0 Category: Chess engine ; Style: mind-bending
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>

typedef struct {
    int x, y;
} Point;

typedef struct {
    int value;
    bool is_king;
} Piece;

typedef struct {
    Piece pieces[8][8];
} Board;

void print_board(Board *board)
{
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            printf("%c", board->pieces[i][j].value);
        }
        printf("\n");
    }
}

bool is_valid_move(Board *board, Point from, Point to)
{
    if (from.x < 0 || from.x > 7 || from.y < 0 || from.y > 7) {
        return false;
    }
    if (to.x < 0 || to.x > 7 || to.y < 0 || to.y > 7) {
        return false;
    }
    Piece *piece = &board->pieces[from.x][from.y];
    switch (piece->value) {
    case 'P':
        if (piece->is_king) {
            return abs(to.x - from.x) <= 1 && abs(to.y - from.y) <= 1;
        } else {
            return from.y == 6 && to.y == 4 && from.x == to.x;
        }
    case 'N':
        return abs(to.x - from.x) == 2 && abs(to.y - from.y) == 1;
    case 'B':
        return abs(to.x - from.x) == abs(to.y - from.y);
    case 'R':
        return to.x == from.x || to.y == from.y;
    case 'Q':
        return to.x == from.x || to.y == from.y || abs(to.x - from.x) == abs(to.y - from.y);
    case 'K':
        return abs(to.x - from.x) <= 1 && abs(to.y - from.y) <= 1;
    default:
        return false;
    }
}

Board *make_move(Board *board, Point from, Point to)
{
    Board *new_board = malloc(sizeof(Board));
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            new_board->pieces[i][j] = board->pieces[i][j];
        }
    }
    Piece *piece = &new_board->pieces[from.x][from.y];
    new_board->pieces[to.x][to.y] = *piece;
    new_board->pieces[from.x][from.y].value = ' ';
    if (piece->value == 'P' && to.y == 0) {
        new_board->pieces[to.x][to.y].value = 'Q';
        new_board->pieces[to.x][to.y].is_king = true;
    }
    return new_board;
}

int evaluate_board(Board *board)
{
    int score = 0;
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            Piece *piece = &board->pieces[i][j];
            switch (piece->value) {
            case 'P':
                score += 1;
                break;
            case 'N':
                score += 3;
                break;
            case 'B':
                score += 3;
                break;
            case 'R':
                score += 5;
                break;
            case 'Q':
                score += 9;
                break;
            case 'K':
                score += 1000;
                break;
            }
        }
    }
    return score;
}

Point *get_best_move(Board *board)
{
    Point *best_move = malloc(sizeof(Point));
    int best_score = -100000;
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            Piece *piece = &board->pieces[i][j];
            if (piece->value == ' ') {
                continue;
            }
            for (int k = 0; k < 8; k++) {
                for (int l = 0; l < 8; l++) {
                    Point to = {k, l};
                    if (is_valid_move(board, (Point){i, j}, to)) {
                        Board *new_board = make_move(board, (Point){i, j}, to);
                        int score = evaluate_board(new_board);
                        if (score > best_score) {
                            best_score = score;
                            *best_move = to;
                        }
                        free(new_board);
                    }
                }
            }
        }
    }
    return best_move;
}

int main()
{
    Board board;
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            board.pieces[i][j].value = ' ';
            board.pieces[i][j].is_king = false;
        }
    }
    board.pieces[0][0].value = 'R';
    board.pieces[0][1].value = 'N';
    board.pieces[0][2].value = 'B';
    board.pieces[0][3].value = 'Q';
    board.pieces[0][4].value = 'K';
    board.pieces[0][5].value = 'B';
    board.pieces[0][6].value = 'N';
    board.pieces[0][7].value = 'R';
    for (int i = 0; i < 8; i++) {
        board.pieces[1][i].value = 'P';
    }
    for (int i = 0; i < 8; i++) {
        board.pieces[6][i].value = 'p';
    }
    board.pieces[7][0].value = 'r';
    board.pieces[7][1].value = 'n';
    board.pieces[7][2].value = 'b';
    board.pieces[7][3].value = 'q';
    board.pieces[7][4].value = 'k';
    board.pieces[7][5].value = 'b';
    board.pieces[7][6].value = 'n';
    board.pieces[7][7].value = 'r';

    print_board(&board);

    Point *best_move = get_best_move(&board);

    printf("Best move: %c%d to %c%d\n", best_move->x + 'a', best_move->y + 1, best_move->x + 'a', best_move->y + 1);
    free(best_move);

    return 0;
}