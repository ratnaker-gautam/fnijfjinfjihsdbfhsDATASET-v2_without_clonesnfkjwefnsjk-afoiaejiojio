//GEMINI-pro DATASET v1.0 Category: Chess AI ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int rank;
    int file;
    int piece;
} Square;

typedef struct {
    Square board[8][8];
    int turn;
    int castle_rights;
    int en_passant;
    int fifty_move_rule;
    int draw_offer;
} Position;

void init_position(Position *pos) {
    int i, j;

    for (i = 0; i < 8; i++) {
        for (j = 0; j < 8; j++) {
            pos->board[i][j].rank = i;
            pos->board[i][j].file = j;
            if (i == 1) {
                pos->board[i][j].piece = 'P';
            } else if (i == 6) {
                pos->board[i][j].piece = 'p';
            } else if (i == 0) {
                switch (j) {
                    case 0:
                    case 7:
                        pos->board[i][j].piece = 'R';
                        break;
                    case 1:
                    case 6:
                        pos->board[i][j].piece = 'N';
                        break;
                    case 2:
                    case 5:
                        pos->board[i][j].piece = 'B';
                        break;
                    case 3:
                        pos->board[i][j].piece = 'Q';
                        break;
                    case 4:
                        pos->board[i][j].piece = 'K';
                        break;
                }
            } else if (i == 7) {
                switch (j) {
                    case 0:
                    case 7:
                        pos->board[i][j].piece = 'r';
                        break;
                    case 1:
                    case 6:
                        pos->board[i][j].piece = 'n';
                        break;
                    case 2:
                    case 5:
                        pos->board[i][j].piece = 'b';
                        break;
                    case 3:
                        pos->board[i][j].piece = 'q';
                        break;
                    case 4:
                        pos->board[i][j].piece = 'k';
                        break;
                }
            } else {
                pos->board[i][j].piece = ' ';
            }
        }
    }

    pos->turn = 'w';
    pos->castle_rights = 0;
    pos->en_passant = -1;
    pos->fifty_move_rule = 0;
    pos->draw_offer = 0;
}

void print_board(Position *pos) {
    int i, j;

    printf("   a b c d e f g h\n");
    printf(" +-----------------+\n");
    for (i = 7; i >= 0; i--) {
        printf("%d|", i + 1);
        for (j = 0; j < 8; j++) {
            printf(" %c", pos->board[i][j].piece);
        }
        printf(" |%d\n", i + 1);
    }
    printf(" +-----------------+\n");
    printf("   a b c d e f g h\n");
}

int main() {
    Position pos;

    init_position(&pos);
    print_board(&pos);

    return 0;
}