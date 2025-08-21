//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 8

typedef enum { EMPTY, PAWN, KNIGHT, BISHOP, ROOK, QUEEN, KING } Piece;
typedef struct {
    Piece type;
    int color; // 0 = Black, 1 = White
} Square;

Square board[SIZE][SIZE];

void initialize_board() {
    Piece setup[8] = { ROOK, KNIGHT, BISHOP, QUEEN, KING, BISHOP, KNIGHT, ROOK };
    for (int i = 0; i < SIZE; i++) {
        board[0][i].type = setup[i];
        board[0][i].color = 0; // Black
        board[1][i].type = PAWN;
        board[1][i].color = 0; // Black
        board[6][i].type = PAWN;
        board[6][i].color = 1; // White
        board[7][i].type = setup[i];
        board[7][i].color = 1; // White
    }
    for (int i = 2; i < 6; i++)
        for (int j = 0; j < SIZE; j++)
            board[i][j].type = EMPTY;
}

void print_board() {
    printf("\n   a b c d e f g h\n");
    for (int i = SIZE - 1; i >= 0; i--) {
        printf("%d ", i + 1);
        for (int j = 0; j < SIZE; j++) {
            char piece = '.';
            if (board[i][j].type != EMPTY) {
                if (board[i][j].color == 1)
                    piece = (board[i][j].type == PAWN) ? 'P' : (board[i][j].type == KNIGHT) ? 'N' : (board[i][j].type == BISHOP) ? 'B' : (board[i][j].type == ROOK) ? 'R' : (board[i][j].type == QUEEN) ? 'Q' : 'K';
                else
                    piece = (board[i][j].type == PAWN) ? 'p' : (board[i][j].type == KNIGHT) ? 'n' : (board[i][j].type == BISHOP) ? 'b' : (board[i][j].type == ROOK) ? 'r' : (board[i][j].type == QUEEN) ? 'q' : 'k';
            }
            printf("%c ", piece);
        }
        printf("%d\n", i + 1);
    }
    printf("   a b c d e f g h\n");
}

int random_move(int color) {
    int from_x, from_y, to_x, to_y;
    do {
        from_x = rand() % SIZE;
        from_y = rand() % SIZE;
        to_x = rand() % SIZE;
        to_y = rand() % SIZE;
    } while (board[from_x][from_y].type == EMPTY || board[from_x][from_y].color != color);
    printf("Moving %c from %d,%d to %d,%d\n", 
           (board[from_x][from_y].color == 1) ? 'P' : 'p', 
           from_x, from_y, to_x, to_y);
    return 1; // Random move made
}

int check_game_over() {
    int white_king = 0, black_king = 0;
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j].type == KING) {
                white_king += board[i][j].color;
                black_king += 1 - board[i][j].color;
            }
        }
    return white_king == 0 || black_king == 0;
}

void surrealist_move(int color) {
    int result = random_move(color);
    if (result) {
        // A metaphor for change; let's just absorb the reality of the move.
        printf("The board transcends into a dream... and the pawns dance reality.\n");
    }
}

int main() {
    srand(time(NULL));
    initialize_board();
    print_board();

    while (!check_game_over()) {
        surrealist_move(1); // White's turn
        print_board();
        if (check_game_over()) break;
        surrealist_move(0); // Black's turn
        print_board();
    }

    printf("The game has melted into the void of existence. We are all but mere shadows.\n");
    return 0;
}