//Falcon2-11B DATASET v1.0 Category: Chess AI ; Style: standalone
#include<stdio.h>
#include<stdlib.h>
#include<time.h>

struct board {
    int row;
    int col;
    char piece;
};

struct player {
    char name[20];
    int color;
};

int checkmate(struct board b[], struct player p[], int col) {
    struct board king[2];
    struct board attacker;

    king[0].row = 0;
    king[1].row = 7;
    king[0].col = 0;
    king[1].col = 0;
    king[0].piece = 'k';
    king[1].piece = 'k';

    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            attacker.row = b[i].row;
            attacker.col = b[j].col;
            attacker.piece = b[j].piece;

            if (attacker.piece == 'k')
                continue;

            if (attacker.row == king[0].row && attacker.col == king[0].col) {
                if (attacker.piece == p[0].color)
                    return 1;
            } else if (attacker.row == king[1].row && attacker.col == king[1].col) {
                if (attacker.piece == p[1].color)
                    return 1;
            }
        }
    }

    return 0;
}

int main() {
    struct player p[2];
    p[0].name[0] = 'A';
    p[0].name[1] = 'I';
    p[0].color = 'b';
    p[1].name[0] = 'O';
    p[1].name[1] = 'P';
    p[1].color = 'w';

    struct board b[8];
    b[0].row = 0;
    b[0].col = 0;
    b[0].piece = 'w';
    b[1].row = 0;
    b[1].col = 1;
    b[1].piece = 'b';
    b[2].row = 1;
    b[2].col = 0;
    b[2].piece = 'w';
    b[3].row = 1;
    b[3].col = 2;
    b[3].piece = 'b';
    b[4].row = 2;
    b[4].col = 1;
    b[4].piece = 'w';
    b[5].row = 2;
    b[5].col = 3;
    b[5].piece = 'b';
    b[6].row = 3;
    b[6].col = 2;
    b[6].piece = 'w';
    b[7].row = 3;
    b[7].col = 4;
    b[7].piece = 'b';

    int result = checkmate(b, p, 'b');
    if (result == 1)
        printf("Black wins\n");
    else if (result == 0)
        printf("Game drawn\n");
    else
        printf("White wins\n");

    return 0;
}