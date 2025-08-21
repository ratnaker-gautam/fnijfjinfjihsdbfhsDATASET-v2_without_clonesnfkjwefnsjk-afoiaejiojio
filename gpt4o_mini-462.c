//GPT-4o-mini DATASET v1.0 Category: Chess engine ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 8
#define EMPTY ' '
#define WHITE 'W'
#define BLACK 'B'

char board[BOARD_SIZE][BOARD_SIZE];

// Initialize the chess board
void init_board() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board[i][j] = EMPTY;
        }
    }
    // Place pieces on the board
    board[0][0] = board[0][7] = WHITE; // Rooks
    board[0][1] = board[0][6] = WHITE; // Knights
    board[0][2] = board[0][5] = WHITE; // Bishops
    board[0][3] = WHITE; // Queen
    board[0][4] = WHITE; // King
    for (int j = 0; j < BOARD_SIZE; j++) {
        board[1][j] = WHITE; // Pawns
    }

    board[7][0] = board[7][7] = BLACK; // Rooks
    board[7][1] = board[7][6] = BLACK; // Knights
    board[7][2] = board[7][5] = BLACK; // Bishops
    board[7][3] = BLACK; // Queen
    board[7][4] = BLACK; // King
    for (int j = 0; j < BOARD_SIZE; j++) {
        board[6][j] = BLACK; // Pawns
    }
}

// Print the chess board
void print_board() {
    for (int i = BOARD_SIZE - 1; i >= 0; i--) {
        printf("%d ", i + 1);
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
    printf("  a b c d e f g h\n");
}

// Move a piece from (src_x, src_y) to (dest_x, dest_y)
int move_piece(int src_x, int src_y, int dest_x, int dest_y) {
    if (src_x < 0 || src_x >= BOARD_SIZE || src_y < 0 || src_y >= BOARD_SIZE ||
        dest_x < 0 || dest_x >= BOARD_SIZE || dest_y < 0 || dest_y >= BOARD_SIZE) {
        printf("Move out of bounds!\n");
        return 0;
    }
    if (board[src_x][src_y] == EMPTY) {
        printf("No piece at source!\n");
        return 0;
    }
    // Implement basic move logic (you can expand this)
    char piece = board[src_x][src_y];
    // Capture logic (simplified)
    if (board[dest_x][dest_y] != EMPTY && 
        board[dest_x][dest_y] != piece) {
        board[dest_x][dest_y] = piece; // Capture the opponent's piece
    } else if (board[dest_x][dest_y] == piece) {
        printf("Cannot move to your own piece!\n");
        return 0;
    }
    board[dest_x][dest_y] = piece;
    board[src_x][src_y] = EMPTY;
    return 1;
}

// Simple move parser
void parse_move(const char *move) {
    int src_x = 8 - (move[1] - '0'); // 0 to 7
    int src_y = move[0] - 'a'; // 0 to 7
    int dest_x = 8 - (move[3] - '0');
    int dest_y = move[2] - 'a';

    if (move_piece(src_x, src_y, dest_x, dest_y)) {
        printf("Moved %c from %s to %s\n", 
               board[dest_x][dest_y], move, move + 2);
    }
}

// Main game loop
void game_loop() {
    char input[5];
    while (1) {
        print_board();
        printf("Enter your move (e.g., e2 e4): ");
        if (fgets(input, sizeof(input), stdin) == NULL) {
            break; // Exit on EOF
        }
        if (strcmp(input, "exit\n") == 0) {
            break; // Exit command
        }
        parse_move(input);
    }
}

int main() {
    init_board();
    game_loop();
    return 0;
}