//GEMINI-pro DATASET v1.0 Category: Chess AI ; Style: Linus Torvalds
// Linus's Chess AI

// Standard crap
#include <stdio.h>
#include <stdlib.h>

// Chess piece values
#define PAWN 1
#define KNIGHT 3
#define BISHOP 3
#define ROOK 5
#define QUEEN 9
#define KING 1000000

// Board dimensions
#define BOARD_WIDTH 8
#define BOARD_HEIGHT 8

// Board representation
char board[BOARD_HEIGHT][BOARD_WIDTH];

// Piece movement deltas
int piece_deltas[6][2] = {
    {1, 0},  // Up
    {0, 1},  // Right
    {-1, 0}, // Down
    {0, -1}, // Left
    {-1, -1}, // Diagonal up-left
    {1, 1},  // Diagonal down-right
};

// Initialize the board
void init_board() {
    for (int i = 0; i < BOARD_HEIGHT; i++) {
        for (int j = 0; j < BOARD_WIDTH; j++) {
            // Set pawns
            if (i == 1 || i == 6) {
                board[i][j] = 'p';
            }
            // Set other pieces
            else if ((i == 0 || i == 7) && (j == 0 || j == 7)) {
                board[i][j] = 'r';
            } else if ((i == 0 || i == 7) && (j == 1 || j == 6)) {
                board[i][j] = 'n';
            } else if ((i == 0 || i == 7) && (j == 2 || j == 5)) {
                board[i][j] = 'b';
            } else if ((i == 0 || i == 7) && j == 3) {
                board[i][j] = 'q';
            } else if ((i == 0 || i == 7) && j == 4) {
                board[i][j] = 'k';
            }
            // Set empty spaces
            else {
                board[i][j] = ' ';
            }
        }
    }
}

// Print the board
void print_board() {
    for (int i = 0; i < BOARD_HEIGHT; i++) {
        for (int j = 0; j < BOARD_WIDTH; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

// Get piece value
int get_piece_value(char piece) {
    switch (piece) {
    case 'p':
        return PAWN;
    case 'n':
        return KNIGHT;
    case 'b':
        return BISHOP;
    case 'r':
        return ROOK;
    case 'q':
        return QUEEN;
    case 'k':
        return KING;
    default:
        return 0;
    }
}

// Check if move is valid
int is_valid_move(char piece, int x1, int y1, int x2, int y2) {
    // Check if the piece can move in that direction
    int dx = x2 - x1;
    int dy = y2 - y1;
    int num_deltas = sizeof(piece_deltas) / sizeof(piece_deltas[0]);
    for (int i = 0; i < num_deltas; i++) {
        if (dx == piece_deltas[i][0] && dy == piece_deltas[i][1]) {
            return 1;
        }
    }
    return 0;
}

// Make a move
void make_move(char piece, int x1, int y1, int x2, int y2) {
    // Check if the move is valid
    if (!is_valid_move(piece, x1, y1, x2, y2)) {
        return;
    }

    // Move the piece
    board[y2][x2] = board[y1][x1];
    board[y1][x1] = ' ';
}

// Get the best move
int get_best_move(char piece, int x, int y) {
    // Get all possible moves
    int num_moves = 0;
    int best_move = 0;
    int best_score = -1;
    for (int i = 0; i < BOARD_WIDTH; i++) {
        for (int j = 0; j < BOARD_HEIGHT; j++) {
            if (is_valid_move(piece, x, y, i, j)) {
                num_moves++;

                // Calculate the score of the move
                int score = get_piece_value(board[j][i]);
                if (score > best_score) {
                    best_score = score;
                    best_move = num_moves;
                }
            }
        }
    }

    // Return the best move
    return best_move;
}

// Play the game
void play_game() {
    // Initialize the board
    init_board();

    // Print the board
    print_board();

    // Loop until the game is over
    while (1) {
        // Get the player's move
        int x1, y1, x2, y2;
        scanf("%d %d %d %d", &x1, &y1, &x2, &y2);

        // Make the move
        make_move(board[y1][x1], x1, y1, x2, y2);

        // Print the board
        print_board();

        // Check if the game is over
        if (board[y2][x2] == 'k') {
            printf("Checkmate! You win!\n");
            break;
        }

        // Get the computer's move
        char piece = board[y2][x2];
        int best_move = get_best_move(piece, x2, y2);

        // Make the move
        make_move(piece, x2, y2, best_move, 0);

        // Print the board
        print_board();

        // Check if the game is over
        if (board[best_move][0] == 'k') {
            printf("Checkmate! You lose!\n");
            break;
        }
    }
}

int main() {
    // Play the game
    play_game();

    return 0;
}