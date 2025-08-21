//GPT-4o-mini DATASET v1.0 Category: Chess engine ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 8
#define WHITE 'W'
#define BLACK 'B'

char board[BOARD_SIZE][BOARD_SIZE];

// Function prototypes
void init_board();
void print_board();
int is_valid_move(int startX, int startY, int endX, int endY, char player);
void make_move(int startX, int startY, int endX, int endY);
int check_winner();

int main() {
    char player = WHITE;
    int startX, startY, endX, endY;
    int winner = 0;

    // Initialize the chessboard
    init_board();
    
    printf("Welcome to the Chess Game!\n");
    print_board();

    // Main game loop
    while (winner == 0) {
        printf("Player %c, enter your move (startX startY endX endY): ", player);
        scanf("%d %d %d %d", &startX, &startY, &endX, &endY);

        if (is_valid_move(startX, startY, endX, endY, player)) {
            make_move(startX, startY, endX, endY);
            print_board();
            winner = check_winner();
            player = (player == WHITE) ? BLACK : WHITE; // Switch player
        } else {
            printf("Invalid move! Try again.\n");
        }
    }

    printf("Player %c wins the game!\n", (winner == WHITE) ? WHITE : BLACK);
    return 0;
}

// Initialize the chess board with pieces
void init_board() {
    const char* initial_setup[BOARD_SIZE] = {
        "rnbqkbnr",
        "pppppppp",
        "........",
        "........",
        "........",
        "........",
        "PPPPPPPP",
        "RNBQKBNR"
    };

    for (int i = 0; i < BOARD_SIZE; i++) {
        strcpy(board[i], initial_setup[i]);
    }
}

// Print the chess board
void print_board() {
    printf("\n  A B C D E F G H\n");
    printf("  ----------------\n");

    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d|", 8 - i);
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c|", board[i][j] == '.' ? ' ' : board[i][j]);
        }
        printf("\n  ----------------\n");
    }
}

// Check if a move is valid (simple version)
int is_valid_move(int startX, int startY, int endX, int endY, char player) {
    // Basic boundary checks
    if (startX < 0 || startX >= BOARD_SIZE || startY < 0 || startY >= BOARD_SIZE ||
        endX < 0 || endX >= BOARD_SIZE || endY < 0 || endY >= BOARD_SIZE) {
        return 0;
    }

    char piece = board[startX][startY];
    char target = board[endX][endY];

    // Check if the player is moving their own piece
    if ((player == WHITE && piece >= 'a') || (player == BLACK && piece <= 'Z')) {
        return 0;
    }

    // A simple condition to avoid moving to your own piece
    if ((player == WHITE && target >= 'A' && target <= 'Z') ||
        (player == BLACK && target >= 'a' && target <= 'z')) {
        return 0;
    }

    // Currently only allowing empty moves for simplicity
    if (target == '.') {
        return 1; // Valid move
    }

    return 0;
}

// Make a move on the board
void make_move(int startX, int startY, int endX, int endY) {
    board[endX][endY] = board[startX][startY];
    board[startX][startY] = '.';
}

// Check if there is a winner (very simplified)
int check_winner() {
    int white_count = 0, black_count = 0;

    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] >= 'A' && board[i][j] <= 'Z') {
                white_count++;
            } else if (board[i][j] >= 'a' && board[i][j] <= 'z') {
                black_count++;
            }
        }
    }

    if (white_count == 0) return BLACK; // Black wins
    if (black_count == 0) return WHITE; // White wins

    return 0; // No winner yet
}