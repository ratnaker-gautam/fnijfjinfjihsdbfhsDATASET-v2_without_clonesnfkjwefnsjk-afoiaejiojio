//GPT-4o-mini DATASET v1.0 Category: Chess engine ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 8

char *pieces[] = {" ", "♟", "♞", "♝", "♜", "♛", "♚", " ", 
                  "♙", "♘", "♗", "♖", "♕", "♔", " "};

char board[BOARD_SIZE][BOARD_SIZE];

void initialize_board() {
    // Setup the funny chess pieces
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board[i][j] = pieces[0][0]; // Start with empty space
        }
    }

    // Place the pawns
    for (int i = 0; i < BOARD_SIZE; i++) {
        board[1][i] = pieces[1][0]; // Black Pawns
        board[6][i] = pieces[8][0]; // White Pawns
    }

    // Place non-pawn pieces
    char *row_pieces = "♜♞♝♛♚  ♟♞♝♛♚";
    for (int i = 0; i < 8; i++) {
        board[0][i] = row_pieces[i]; // Black Pieces
        board[7][i] = pieces[i + 8][0]; // White Pieces
    }
}

void print_board() {
    printf("Funny Chess Board:\n");
    for (int i = BOARD_SIZE - 1; i >= 0; i--) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%s ", pieces[pieces[0][0] == board[i][j] ? 0 : 
                           board[i][j] == pieces[1][0] ? 1 : 
                           board[i][j] == pieces[8][0] ? 8 : 
                           board[i][j] == pieces[2][0] ? 2 : 
                           board[i][j] == pieces[3][0] ? 3 : 
                           board[i][j] == pieces[4][0] ? 4 : 
                           board[i][j] == pieces[5][0] ? 5 : 
                           board[i][j] == pieces[6][0] ? 6 : 
                           board[i][j] == pieces[7][0] ? 7 : 0]);
        }
        printf("\n");
    }
}

int is_valid_move(int from_row, int from_col, int to_row, int to_col) {
    // Move validity is a very theoretical concept here.
    // If the target square is empty or occupied by the opponent it's valid (mostly).
    return (to_row >= 0 && to_row < BOARD_SIZE && 
            to_col >= 0 && to_col < BOARD_SIZE &&
            (board[to_row][to_col] == pieces[0][0] || // Empty square
             (board[from_row][from_col] < 8 && board[to_row][to_col] >= 8) || // Capture black piece
             (board[from_row][from_col] >= 8 && board[to_row][to_col] < 8))); // Capture white piece
}

void move_piece(int from_row, int from_col, int to_row, int to_col) {
    board[to_row][to_col] = board[from_row][from_col]; // Move piece
    board[from_row][from_col] = pieces[0][0]; // Empty old spot
}

void funny_ai_move() {
    int from_row, from_col, to_row, to_col;
    // Just make a random move for simplicity
    from_row = rand() % BOARD_SIZE;
    from_col = rand() % BOARD_SIZE;

    if (board[from_row][from_col] != pieces[0][0]) { // Only move if there is a piece
        to_row = rand() % BOARD_SIZE;
        to_col = rand() % BOARD_SIZE;

        if (is_valid_move(from_row, from_col, to_row, to_col)) {
            move_piece(from_row, from_col, to_row, to_col);
            printf("AI giggles and moves from %d,%d to %d,%d!\n", from_row, from_col, to_row, to_col);
        } else {
            printf("AI tried to move but tripped over its own feet!\n");
        }
    } else {
        printf("AI looks around and realizes it has no pieces to move! HAHA!\n");
    }
}

int main() {
    srand(time(NULL));
    initialize_board();
    while (1) {
        print_board();
        funny_ai_move();
        
        char input[5];
        printf("Your turn (e.g. e2 e4): ");
        fgets(input, sizeof(input), stdin);
        
        int from_row = input[1] - '1';
        int from_col = input[0] - 'a';
        int to_row = input[4] - '1';
        int to_col = input[3] - 'a';

        if (is_valid_move(from_row, from_col, to_row, to_col)) {
            move_piece(from_row, from_col, to_row, to_col);
            printf("You moved from %d,%d to %d,%d!\n", from_row, from_col, to_row, to_col);
        } else {
            printf("Oops! That move is a total flop!\n");
        }
    }
    return 0;
}