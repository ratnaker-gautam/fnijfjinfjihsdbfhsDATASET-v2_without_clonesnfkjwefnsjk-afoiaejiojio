//GPT-4o-mini DATASET v1.0 Category: Chess engine ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 8
#define WHITE 1
#define BLACK -1
#define EMPTY 0

typedef struct {
    int board[BOARD_SIZE][BOARD_SIZE];
    int turn;
} ChessGame;

void initialize_board(ChessGame *game) {
    memset(game->board, 0, sizeof(game->board));
    // Initialize White Pieces
    game->board[0][0] = game->board[0][7] = 1; // Rook
    game->board[0][1] = game->board[0][6] = 2; // Knight
    game->board[0][2] = game->board[0][5] = 3; // Bishop
    game->board[0][3] = 4; // Queen
    game->board[0][4] = 5; // King
    for (int col = 0; col < BOARD_SIZE; col++) {
        game->board[1][col] = 6; // Pawns
    }

    // Initialize Black Pieces
    game->board[7][0] = -1; // Rook
    game->board[7][1] = -2; // Knight
    game->board[7][2] = -3; // Bishop
    game->board[7][3] = -4; // Queen
    game->board[7][4] = -5; // King
    for (int col = 0; col < BOARD_SIZE; col++) {
        game->board[6][col] = -6; // Pawns
    }
    
    game->turn = WHITE;
}

void print_board(ChessGame *game) {
    for (int row = BOARD_SIZE - 1; row >= 0; row--) {
        printf("%d  ", row + 1);
        for (int col = 0; col < BOARD_SIZE; col++) {
            char piece;
            switch (game->board[row][col]) {
                case 1: piece = 'R'; break;
                case 2: piece = 'N'; break;
                case 3: piece = 'B'; break;
                case 4: piece = 'Q'; break;
                case 5: piece = 'K'; break;
                case 6: piece = 'P'; break;
                case -1: piece = 'r'; break;
                case -2: piece = 'n'; break;
                case -3: piece = 'b'; break;
                case -4: piece = 'q'; break;
                case -5: piece = 'k'; break;
                case -6: piece = 'p'; break;
                default: piece = '.'; break;
            }
            printf("%c ", piece);
        }
        printf("\n");
    }
    printf("   a b c d e f g h\n");
    printf("Turn: %s\n", (game->turn == WHITE) ? "White" : "Black");
}

int main() {
    ChessGame game;
    initialize_board(&game);

    char command[100];

    while (1) {
        print_board(&game);
        printf("Enter your move (e.g. e2 e4) or 'exit': ");
        fgets(command, sizeof(command), stdin);

        if (strncmp(command, "exit", 4) == 0) {
            break; // Exit the game
        }

        // [Placeholder for future move parsing]
        printf("Received command: %s", command); // Just print the command for now
        // Here you should parse the input and update the game state accordingly
    }

    return 0;
}