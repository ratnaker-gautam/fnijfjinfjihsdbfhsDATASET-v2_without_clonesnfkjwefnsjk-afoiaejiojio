//GPT-4o-mini DATASET v1.0 Category: Chess engine ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 8

// Define piece characters
#define EMPTY ' '
#define WHITE_PAWN 'P'
#define BLACK_PAWN 'p'
#define WHITE_ROOK 'R'
#define BLACK_ROOK 'r'
// ... Add other pieces as necessary

char board[BOARD_SIZE][BOARD_SIZE];

// Function declarations
void initialize_board();
void print_board();
int move_piece(int start_row, int start_col, int end_row, int end_col);
int is_valid_move(int start_row, int start_col, int end_row, int end_col);

int main() {
    initialize_board();
    print_board();

    char move[10];
    while (1) {
        printf("Enter your move (e.g., e2 e4): ");
        fgets(move, sizeof(move), stdin);
        
        int start_row = 8 - (move[1] - '0');
        int start_col = move[0] - 'a';
        int end_row = 8 - (move[4] - '0');
        int end_col = move[3] - 'a';

        if (move_piece(start_row, start_col, end_row, end_col)) {
            print_board();
        } else {
            printf("Invalid move! Please try again.\n");
        }
    }

    return 0;
}

void initialize_board() {
    const char* initial_config = 
        "R N B Q K B N R\n"
        "P P P P P P P P\n"
        "              \n"
        "              \n"
        "              \n"
        "              \n"
        "p p p p p p p p\n"
        "r n b q k b n r\n";

    char* token;
    int row = 0;
    token = strtok(initial_config, "\n");
    while (token != NULL && row < BOARD_SIZE) {
        for (int col = 0; col < BOARD_SIZE; col++) {
            board[row][col] = (col < strlen(token) && token[col] != ' ') ? token[col] : EMPTY;
        }
        row++;
        token = strtok(NULL, "\n");
    }
}

void print_board() {
    printf("  a b c d e f g h\n");
    printf(" +----------------\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d|", 8 - i);
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
    printf(" +----------------\n");
}

int move_piece(int start_row, int start_col, int end_row, int end_col) {
    if (!is_valid_move(start_row, start_col, end_row, end_col)) {
        return 0; // Invalid move
    }

    // Move piece
    board[end_row][end_col] = board[start_row][start_col];
    board[start_row][start_col] = EMPTY;
    return 1; // Move successful
}

int is_valid_move(int start_row, int start_col, int end_row, int end_col) {
    // Check for out of bounds
    if (start_row < 0 || start_row >= BOARD_SIZE || start_col < 0 || start_col >= BOARD_SIZE ||
        end_row < 0 || end_row >= BOARD_SIZE || end_col < 0 || end_col >= BOARD_SIZE) {
        return 0;
    }

    // Simplistic validation (more complex rules should be implemented)
    return board[start_row][start_col] != EMPTY;
}