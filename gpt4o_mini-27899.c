//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 8

typedef enum { EMPTY, PAWN, ROOK, KNIGHT, BISHOP, QUEEN, KING } Piece;
typedef enum { WHITE, BLACK } Color;

typedef struct {
    Piece piece;
    Color color;
} Square;

Square board[SIZE][SIZE];

void initialize_board() {
    // Initialize empty squares
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j].piece = EMPTY;
            board[i][j].color = WHITE;  // color field is irrelevant for empty squares
        }
    }

    // Setup pawns
    for (int i = 0; i < SIZE; i++) {
        board[1][i].piece = PAWN;
        board[1][i].color = WHITE;
        board[6][i].piece = PAWN;
        board[6][i].color = BLACK;
    }

    // Setup rooks
    board[0][0] = (Square){ ROOK, WHITE };
    board[0][7] = (Square){ ROOK, WHITE };
    board[7][0] = (Square){ ROOK, BLACK };
    board[7][7] = (Square){ ROOK, BLACK };

    // Setup knights
    board[0][1] = (Square){ KNIGHT, WHITE };
    board[0][6] = (Square){ KNIGHT, WHITE };
    board[7][1] = (Square){ KNIGHT, BLACK };
    board[7][6] = (Square){ KNIGHT, BLACK };

    // Setup bishops
    board[0][2] = (Square){ BISHOP, WHITE };
    board[0][5] = (Square){ BISHOP, WHITE };
    board[7][2] = (Square){ BISHOP, BLACK };
    board[7][5] = (Square){ BISHOP, BLACK };

    // Setup queens and kings
    board[0][3] = (Square){ QUEEN, WHITE };
    board[0][4] = (Square){ KING, WHITE };
    board[7][3] = (Square){ QUEEN, BLACK };
    board[7][4] = (Square){ KING, BLACK };
}

void print_board() {
    for (int i = SIZE - 1; i >= 0; i--) {
        for (int j = 0; j < SIZE; j++) {
            char piece_char = '.';
            if (board[i][j].piece != EMPTY) {
                switch (board[i][j].piece) {
                    case PAWN:   piece_char = (board[i][j].color == WHITE) ? 'P' : 'p'; break;
                    case ROOK:   piece_char = (board[i][j].color == WHITE) ? 'R' : 'r'; break;
                    case KNIGHT: piece_char = (board[i][j].color == WHITE) ? 'N' : 'n'; break;
                    case BISHOP: piece_char = (board[i][j].color == WHITE) ? 'B' : 'b'; break;
                    case QUEEN:  piece_char = (board[i][j].color == WHITE) ? 'Q' : 'q'; break;
                    case KING:   piece_char = (board[i][j].color == WHITE) ? 'K' : 'k'; break;
                    default: break;
                }
            }
            printf("%c ", piece_char);
        }
        printf("\n");
    }
}

int is_valid_move(int src_x, int src_y, int dest_x, int dest_y) {
    // Very basic bounds check
    if (src_x < 0 || src_x >= SIZE || src_y < 0 || src_y >= SIZE || 
        dest_x < 0 || dest_x >= SIZE || dest_y < 0 || dest_y >= SIZE) {
        return 0;
    }

    // Check if destination square does not have a piece of the same color
    return !(board[dest_x][dest_y].piece != EMPTY && 
             board[dest_x][dest_y].color == board[src_x][src_y].color);
}

void random_move(Color color) {
    int made_move = 0;
    while (!made_move) {
        int src_x = rand() % SIZE;
        int src_y = rand() % SIZE;
        int dest_x = rand() % SIZE;
        int dest_y = rand() % SIZE;

        if (board[src_x][src_y].color == color && is_valid_move(src_x, src_y, dest_x, dest_y)) {
            board[dest_x][dest_y] = board[src_x][src_y];
            board[src_x][src_y].piece = EMPTY;
            made_move = 1;
        }
    }
}

int main() {
    srand(time(NULL));
    initialize_board();

    Color turn = WHITE;
    while (1) {
        print_board();
        if (turn == WHITE) {
            int src_x, src_y, dest_x, dest_y;
            printf("Enter your move (src_x src_y dest_x dest_y): ");
            scanf("%d %d %d %d", &src_x, &src_y, &dest_x, &dest_y);
            if (is_valid_move(src_x, src_y, dest_x, dest_y)) {
                board[dest_x][dest_y] = board[src_x][src_y];
                board[src_x][src_y].piece = EMPTY;
                turn = BLACK;
            } else {
                printf("Invalid move! Try again.\n");
            }
        } else {
            printf("AI's turn...\n");
            random_move(BLACK);
            turn = WHITE;
        }
    }
    return 0;
}