//GEMINI-pro DATASET v1.0 Category: Chess engine ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define chess board and piece movements
char board[8][8];
int piece_moves[6][8] = {
    {1, -1, 1, -1, 0, 0, 0, 0},  // Pawn
    {1, 1, 1, -1, 0, 0, 0, 0},  // Knight
    {1, -1, 0, 0, 1, -1, 0, 0},   // Bishop
    {1, -1, 0, 0, 0, 0, 1, -1},   // Rook
    {1, -1, 0, 0, 1, -1, 1, -1},  // Queen
    {0, 0, 1, -1, 0, 0, 0, 0}   // King
};

// A board-flipping function to ease black side thinking
void flip_board() {
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 4; j++) {
            char temp = board[i][j];
            board[i][j] = board[i][7 - j];
            board[i][7 - j] = temp;
        }
    }
}

// A function to print the chess board
void print_board() {
    printf("   a b c d e f g h\n");
    for (int i = 0; i < 8; i++) {
        printf("%d ", 8 - i);
        for (int j = 0; j < 8; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

// A function to initialize the chess board
void initialize_board() {
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            if (i == 1 || i == 6) {
                board[i][j] = 'P';
            } else if (i == 0 || i == 7) {
                switch (j) {
                    case 0:
                    case 7:
                        board[i][j] = 'R';
                        break;
                    case 1:
                    case 6:
                        board[i][j] = 'N';
                        break;
                    case 2:
                    case 5:
                        board[i][j] = 'B';
                        break;
                    case 3:
                        board[i][j] = 'Q';
                        break;
                    case 4:
                        board[i][j] = 'K';
                        break;
                }
            } else {
                board[i][j] = ' ';
            }
        }
    }
}

// A function to check if a move is valid
int is_valid_move(int from_x, int from_y, int to_x, int to_y) {
    // Check if the move is within the bounds of the board
    if (from_x < 0 || from_x >= 8 || from_y < 0 || from_y >= 8 ||
        to_x < 0 || to_x >= 8 || to_y < 0 || to_y >= 8) {
        return 0;
    }
    
    // Check if the move is a valid move for the piece
    int piece_type = board[from_x][from_y];
    int dx = abs(to_x - from_x);
    int dy = abs(to_y - from_y);
    switch (piece_type) {
        case 'P':
            return (dx == 1 && dy == 1) || (dx == 0 && dy == 1);
        case 'N':
            return (dx == 2 && dy == 1) || (dx == 1 && dy == 2);
        case 'B':
            return dx == dy;
        case 'R':
            return dx == 0 || dy == 0;
        case 'Q':
            return dx == dy || dx == 0 || dy == 0;
        case 'K':
            return dx <= 1 && dy <= 1;
    }
    return 0;
}

// A function to make a move
void make_move(int from_x, int from_y, int to_x, int to_y) {
    board[to_x][to_y] = board[from_x][from_y];
    board[from_x][from_y] = ' ';
}

// A function to check if the king is in check
int is_king_in_check(int color) {
    int king_x, king_y;
    // Find the king's position
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            if (color == 'w' && board[i][j] == 'K') {
                king_x = i;
                king_y = j;
            }
            else if (color == 'b' && board[i][j] == 'k') {
                king_x = i;
                king_y = j;
            }
        }
    }
    
    // Check if any opponent's piece can attack the king
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            if ((color == 'w' && islower(board[i][j])) ||
                (color == 'b' && isupper(board[i][j]))) {
                if (is_valid_move(i, j, king_x, king_y)) {
                    return 1;
                }
            }
        }
    }
    
    return 0;
}

// A function to check if the game is in stalemate
int is_stalemate(int color) {
    // Check if there are any legal moves for the player
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            if ((color == 'w' && isupper(board[i][j])) ||
                (color == 'b' && islower(board[i][j]))) {
                for (int k = 0; k < 8; k++) {
                    for (int l = 0; l < 8; l++) {
                        if (is_valid_move(i, j, k, l)) {
                            return 0;
                        }
                    }
                }
            }
        }
    }
    
    return 1;
}

// A function to play a chess game
void play_chess() {
    // Initialize the chess board
    initialize_board();
    
    // Play the game
    int turn = 'w';
    while (1) {
        // Print the board
        flip_board();
        print_board();
        flip_board();
        
        // Get the player's move
        int from_x, from_y, to_x, to_y;
        printf("Enter your move (%c's turn): ", turn);
        scanf("%d %d %d %d", &from_x, &from_y, &to_x, &to_y);
        
        // Make the move
        make_move(from_x, from_y, to_x, to_y);
        
        // Check if the king is in check
        if (is_king_in_check(turn)) {
            printf("Check!\n");
        }
        
        // Check if the game is in stalemate
        if (is_stalemate(turn)) {
            printf("Stalemate!\n");
            break;
        }
        
        // Switch turns
        turn = turn == 'w' ? 'b' : 'w';
    }
}

int main() {
    // Play the game
    play_chess();
    
    return 0;
}