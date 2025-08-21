//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 8

typedef enum { EMPTY, PAWN, KNIGHT, BISHOP, ROOK, QUEEN, KING } PieceType;
typedef enum { WHITE, BLACK } Player;

typedef struct {
    PieceType type;
    Player player;
} Piece;

typedef struct {
    Piece grid[SIZE][SIZE];
} Board;

void init_board(Board *board) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board->grid[i][j].type = EMPTY;
            board->grid[i][j].player = WHITE; // Not relevant for empty cells
        }
    }

    // Initialize the pieces for both players
    for (int i = 0; i < SIZE; i++) {
        board->grid[1][i] = (Piece){PAWN, WHITE}; // White pawns
        board->grid[6][i] = (Piece){PAWN, BLACK}; // Black pawns
    }
    board->grid[0][0] = (Piece){ROOK, WHITE};
    board->grid[0][1] = (Piece){KNIGHT, WHITE};
    board->grid[0][2] = (Piece){BISHOP, WHITE};
    board->grid[0][3] = (Piece){QUEEN, WHITE};
    board->grid[0][4] = (Piece){KING, WHITE};
    board->grid[0][5] = (Piece){BISHOP, WHITE};
    board->grid[0][6] = (Piece){KNIGHT, WHITE};
    board->grid[0][7] = (Piece){ROOK, WHITE};

    board->grid[7][0] = (Piece){ROOK, BLACK};
    board->grid[7][1] = (Piece){KNIGHT, BLACK};
    board->grid[7][2] = (Piece){BISHOP, BLACK};
    board->grid[7][3] = (Piece){QUEEN, BLACK};
    board->grid[7][4] = (Piece){KING, BLACK};
    board->grid[7][5] = (Piece){BISHOP, BLACK};
    board->grid[7][6] = (Piece){KNIGHT, BLACK};
    board->grid[7][7] = (Piece){ROOK, BLACK};
}

void print_board(const Board *board) {
    for (int i = SIZE - 1; i >= 0; i--) {
        for (int j = 0; j < SIZE; j++) {
            char piece_char = '.';
            switch (board->grid[i][j].type) {
                case PAWN:   piece_char = 'P'; break;
                case KNIGHT: piece_char = 'N'; break;
                case BISHOP: piece_char = 'B'; break;
                case ROOK:   piece_char = 'R'; break;
                case QUEEN:  piece_char = 'Q'; break;
                case KING:   piece_char = 'K'; break;
                default: break;
            }
            if (board->grid[i][j].player == BLACK) 
                piece_char = piece_char + 32; // Convert to lowercase

            printf("%c ", piece_char);
        }
        printf("\n");
    }
    printf("\n");
}

int random_move(const Board *board, Player player) {
    srand(time(NULL));
    int x, y;
    do {
        x = rand() % SIZE;
        y = rand() % SIZE;
    } while (board->grid[x][y].player != player);
    
    return x * SIZE + y; // Return the chosen position as a single integer
}

void ai_move(Board *board, Player player) {
    int move = random_move(board, player);
    int x = move / SIZE;
    int y = move % SIZE;

    // Move the piece to a random empty square
    int new_x, new_y;
    do {
        new_x = rand() % SIZE;
        new_y = rand() % SIZE;
    } while (board->grid[new_x][new_y].type != EMPTY);

    board->grid[new_x][new_y] = board->grid[x][y]; // Move the piece
    board->grid[x][y].type = EMPTY; // Clear the old position
}

int main() {
    Board board;
    init_board(&board);
    print_board(&board);

    Player current_player = WHITE;

    for (int turn = 0; turn < 10; turn++) { // Simulate some moves
        printf("Turn %d: Current Player: %s\n", turn + 1, (current_player == WHITE) ? "White" : "Black");
        ai_move(&board, current_player);
        print_board(&board); 
        current_player = (current_player == WHITE) ? BLACK : WHITE; // Switch players
    }

    return 0;
}