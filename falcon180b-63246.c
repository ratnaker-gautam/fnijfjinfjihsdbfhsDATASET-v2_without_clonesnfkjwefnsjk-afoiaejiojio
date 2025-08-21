//Falcon-180B DATASET v1.0 Category: Chess AI ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 8
#define PIECE_TYPES 6

typedef struct {
    int x, y;
} Point;

typedef struct {
    char name[20];
    char symbol;
} Piece;

Piece pieces[PIECE_TYPES] = {
    {"Pawn", 'p'},
    {"Rook", 'r'},
    {"Knight", 'n'},
    {"Bishop", 'b'},
    {"Queen", 'q'},
    {"King", 'k'}
};

void print_board(char board[BOARD_SIZE][BOARD_SIZE]) {
    for(int i=0; i<BOARD_SIZE; i++) {
        for(int j=0; j<BOARD_SIZE; j++) {
            if(board[i][j]!= '\0') {
                printf("%c ", board[i][j]);
            } else {
                printf("- ");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(0));

    char board[BOARD_SIZE][BOARD_SIZE] = {
        {'r', 'n', 'b', 'q', 'k', 'b', 'n', 'r'},
        {'p', 'p', 'p', 'p', 'p', 'p', 'p', 'p'},
        {'-', '-', '-', '-', '-', '-', '-', '-'},
        {'-', '-', '-', '-', '-', '-', '-', '-'},
        {'-', '-', '-', '-', '-', '-', '-', '-'},
        {'-', '-', '-', '-', '-', '-', '-', '-'},
        {'-', '-', '-', '-', '-', '-', '-', '-'},
        {'r', 'n', 'b', 'q', 'k', 'b', 'n', 'r'}
    };

    print_board(board);

    return 0;
}