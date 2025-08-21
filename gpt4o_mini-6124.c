//GPT-4o-mini DATASET v1.0 Category: Chess engine ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 8
#define WHITE 0
#define BLACK 1

char *pieces[2][6] = {
    {" ♖ ", " ♘ ", " ♗ ", " ♕ ", " ♔ ", "   "}, // White pieces
    {" ♜ ", " ♞ ", " ♟ ", " ♛ ", " ♚ ", "   "}  // Black pieces
};

typedef struct {
    char board[BOARD_SIZE][BOARD_SIZE];
    int turn;
} GameState;

void initialize_game(GameState *game) {
    strcpy(game->board[0], "rnbqkbnr");
    strcpy(game->board[1], "pppppppp");
    strcpy(game->board[6], "PPPPPPPP");
    strcpy(game->board[7], "RNBQKBNR");
    for (int i = 2; i < 6; i++)
        strcpy(game->board[i], "        ");
    game->turn = WHITE;
}

void print_board(const GameState *game) {
    printf("  a b c d e f g h\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", 8 - i);
        for (int j = 0; j < BOARD_SIZE; j++) {
            char piece = game->board[i][j];
            if (piece == ' ') {
                printf(" . ");
            } else if (piece == 'P') {
                printf("%s", pieces[WHITE][5]);
            } else if (piece == 'R') {
                printf("%s", pieces[WHITE][0]);
            } else if (piece == 'N') {
                printf("%s", pieces[WHITE][1]);
            } else if (piece == 'B') {
                printf("%s", pieces[WHITE][2]);
            } else if (piece == 'Q') {
                printf("%s", pieces[WHITE][3]);
            } else if (piece == 'K') {
                printf("%s", pieces[WHITE][4]);
            } else if (piece == 'r') {
                printf("%s", pieces[BLACK][0]);
            } else if (piece == 'n') {
                printf("%s", pieces[BLACK][1]);
            } else if (piece == 'b') {
                printf("%s", pieces[BLACK][2]);
            } else if (piece == 'q') {
                printf("%s", pieces[BLACK][3]);
            } else if (piece == 'k') {
                printf("%s", pieces[BLACK][4]);
            } else if (piece == 'p') {
                printf("%s", pieces[BLACK][5]);
            }
        }
        printf("%d\n", 8 - i);
    }
    printf("  a b c d e f g h\n");
}

int is_valid_move(const char board[BOARD_SIZE][BOARD_SIZE], 
                  int startX, int startY, int endX, int endY, int player) {
    // Basic move validation (placeholder for real logic)
    if (startX < 0 || startX >= BOARD_SIZE || startY < 0 || startY >= BOARD_SIZE ||
        endX < 0 || endX >= BOARD_SIZE || endY < 0 || endY >= BOARD_SIZE) {
        return 0; // Out of bounds
    }
    
    char piece = board[startX][startY];
    if (player == WHITE && piece >= 'a') return 0; // White cannot move black pieces
    if (player == BLACK && piece <= 'Z') return 0; // Black cannot move white pieces
    return 1; // Move is valid
}

void make_move(GameState *game, const char *move) {
    int startX = 8 - (move[1] - '0');
    int startY = move[0] - 'a';
    int endX = 8 - (move[4] - '0');
    int endY = move[3] - 'a';

    if (is_valid_move(game->board, startX, startY, endX, endY, game->turn)) {
        char piece = game->board[startX][startY];
        game->board[endX][endY] = piece;
        game->board[startX][startY] = ' ';
        game->turn = !game->turn; // Switch turn
    } else {
        printf("Invalid move!\n");
    }
}

int main() {
    GameState game;
    initialize_game(&game);
    
    printf("Welcome to the Simple C Chess Engine!\n");
    print_board(&game);

    while (1) {
        char move[6];
        printf("Enter your move (e.g. e2 e4): ");
        fgets(move, sizeof(move), stdin);
        make_move(&game, move);
        print_board(&game);
    }
    
    return 0;
}